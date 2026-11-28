#import "MetalCompositor.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#import <CoreVideo/CoreVideo.h>
#include <map>
#include <vector>

#include "core/ColorMath.h"

namespace {

constexpr int kMaxGpuLayers = 16;

const char* kShaderSource = R"METAL(
#include <metal_stdlib>
using namespace metal;

struct Uniforms {
  int originX;
  int originY;
  int docW;
  int docH;
  int outW;
  int outH;
  int layerCount;
  int checkerSize;
  int checkerboard;
  int drawBorder;
  int regionW;
  int regionH;
  float scale;
  float dotSpacing;
  float dotRadius;
  float pad0;
  float4 paper;
  float4 checkerLight;
  float4 checkerDark;
  float4 workspace;
  float4 border;
  float4 dotColor;
};

struct LayerParams {
  uint mode;
  float opacity;
  float pad0;
  float pad1;
};

// Tablas del oráculo en texturas: sin pow por fragmento y con el mismo redondeo.
inline float3 toLinear(float3 c, texture2d<float> lut) {
  constexpr sampler s(filter::nearest, address::clamp_to_edge);
  int3 i = int3(rint(clamp(c, 0.0f, 1.0f) * 255.0f));
  return float3(lut.sample(s, float2((i.x + 0.5f) / 256.0f, 0.5f)).r,
                lut.sample(s, float2((i.y + 0.5f) / 256.0f, 0.5f)).r,
                lut.sample(s, float2((i.z + 0.5f) / 256.0f, 0.5f)).r);
}

inline float3 toSrgb(float3 c, texture2d<float> lut) {
  constexpr sampler s(filter::nearest, address::clamp_to_edge);
  int3 i = int3(clamp(c, 0.0f, 1.0f) * 4095.0f);
  return float3(lut.sample(s, float2((i.x + 0.5f) / 4096.0f, 0.5f)).r,
                lut.sample(s, float2((i.y + 0.5f) / 4096.0f, 0.5f)).r,
                lut.sample(s, float2((i.z + 0.5f) / 4096.0f, 0.5f)).r);
}

// Acumula en lineal y cuantiza sólo al final: menos lecturas de tabla.
inline float4 blendOverLinear(float4 dst, float3 srgbSrc, float srcA, float alpha, uint mode) {
  float sa = alpha * srcA;
  if (sa <= 0.0004f) return dst;
  float sr = srgbSrc.r, sg = srgbSrc.g, sb = srgbSrc.b;
  float dr = dst.r, dg = dst.g, db = dst.b;
  if (mode == 1u) {
    sr *= dr; sg *= dg; sb *= db;
  } else if (mode == 2u) {
    sr = 1.0f - (1.0f - sr) * (1.0f - dr);
    sg = 1.0f - (1.0f - sg) * (1.0f - dg);
    sb = 1.0f - (1.0f - sb) * (1.0f - db);
  } else if (mode == 4u) {
    float g = 0.2126f * sr + 0.7152f * sg + 0.0722f * sb;
    sr = sg = sb = g;
  } else if (mode == 3u) {
    return float4(dst.rgb, dst.a * (1.0f - sa));
  }
  float da = dst.a;
  float oa = sa + da * (1.0f - sa);
  if (oa <= 0.0f) return float4(0.0f);
  float w0 = sa / oa, w1 = da * (1.0f - sa) / oa;
  return float4(sr * w0 + dr * w1, sg * w0 + dg * w1, sb * w0 + db * w1, oa);
}

struct VOut {
  float4 pos [[position]];
};

vertex VOut composeVertex(uint vid [[vertex_id]]) {
  float2 p[3] = { float2(-1.0f, -1.0f), float2(3.0f, -1.0f), float2(-1.0f, 3.0f) };
  VOut o;
  o.pos = float4(p[vid], 0.0f, 1.0f);
  return o;
}

fragment float4 composeFragment(VOut in [[stage_in]],
                                constant Uniforms& u [[buffer(0)]],
                                constant LayerParams* params [[buffer(1)]],
                                array<texture2d<float>, 16> layers [[texture(0)]],
                                texture2d<float> linLut [[texture(16)]],
                                texture2d<float> srgbLut [[texture(17)]]) {
  int2 dp = int2(in.pos.xy - 0.5f);
  if (dp.x < 0 || dp.y < 0 || dp.x >= u.outW || dp.y >= u.outH) return float4(0.0f);
  // Misma escala y mismo orden de operaciones que la referencia (derivada del alto).
  int dx = u.originX + int((dp.x + 0.5f) / u.scale);
  int dy = u.originY + int((dp.y + 0.5f) / u.scale);
  if (dx < 0 || dy < 0 || dx >= u.docW || dy >= u.docH) {
    if (u.dotSpacing > 1.0f) {
      float sx = fmod(float(dx) + 65536.0f, u.dotSpacing);
      float sy = fmod(float(dy) + 65536.0f, u.dotSpacing);
      if (sx < u.dotRadius && sy < u.dotRadius) return u.dotColor;
    }
    return u.workspace;
  }

  float4 acc = u.paper;
  if (u.checkerboard != 0) {
    // El damero vive en coordenadas de documento, igual que la referencia.
    int cell = max(2, u.checkerSize);
    bool odd = (((dx / cell) + (dy / cell)) & 1) != 0;
    acc = odd ? u.checkerDark : u.checkerLight;
  }
  acc.rgb = toLinear(acc.rgb, linLut);

  float2 uv = (float2(dx, dy) - float2(u.originX, u.originY) + 0.5f) /
              float2(u.regionW, u.regionH);
  constexpr sampler nearest(filter::nearest, address::clamp_to_edge);
  for (int i = 0; i < 16; ++i) {
    if (i >= u.layerCount) break;
    float4 s = layers[i].sample(nearest, uv);
    if (s.a <= 0.0f) continue;
        acc = blendOverLinear(acc, toLinear(s.rgb, linLut), s.a, params[i].opacity, params[i].mode);
  }

  acc.rgb = toSrgb(acc.rgb, srgbLut);
  if (u.drawBorder != 0) {
    // El oráculo pinta el borde por lados; las esquinas lo reciben dos veces.
    float ba = u.border.a;
    if (dp.x == 0 || dp.x == u.outW - 1)
      acc = float4(acc.rgb * (1.0f - ba) + u.border.rgb * ba, acc.a);
    if (dp.y == 0 || dp.y == u.outH - 1)
      acc = float4(acc.rgb * (1.0f - ba) + u.border.rgb * ba, acc.a);
  }
  return float4(acc.rgb, 1.0f);
}
)METAL";

struct CompUniforms {
  int32_t originX, originY, docW, docH, outW, outH, layerCount, checkerSize;
  int32_t checkerboard, drawBorder, regionW, regionH;
  float scale;
  float dotSpacing;
  float dotRadius;
  float pad[1];  // MSL alinea los float4 a 16: relleno explícito hasta el offset 64.
  float paper[4], checkerLight[4], checkerDark[4], workspace[4], border[4], dotColor[4];
};

struct LayerParams {
  uint32_t mode;
  float opacity;
  float pad0, pad1;
};

struct PixelHolder {
  CVPixelBufferRef buffer;
};

void releasePixelHolder(void* info, const void*, size_t) {
  PixelHolder* holder = static_cast<PixelHolder*>(info);
  CVPixelBufferUnlockBaseAddress(holder->buffer, 0);
  CVPixelBufferRelease(holder->buffer);
  delete holder;
}

struct LayerTexture {
  id<MTLTexture> texture;
  uint64_t revision = 0;
  RectI region{};
  int width = 0, height = 0;
  RectI uploaded{};
  bool valid = false;
};

BOOL gSupported = NO;
BOOL gProbed = NO;

}  // namespace

@implementation MetalCompositor {
  id<MTLDevice> _device;
  id<MTLCommandQueue> _queue;
  id<MTLRenderPipelineState> _pipeline;
  id<MTLSamplerState> _sampler;
  CVPixelBufferRef _surface;
  CVMetalTextureCacheRef _cvCache;
  id<MTLTexture> _linearLut;
  id<MTLTexture> _srgbLut;
  uint64_t _structure;
  int _uploadedTiles;
  id<MTLTexture> _target;
  int _surfaceW, _surfaceH;
  std::map<const Layer*, LayerTexture> _layers;
  CGColorSpaceRef _space;
  uint64_t _textureEpoch;
}

+ (BOOL)isSupported {
  if (!gProbed) {
    gProbed = YES;
    gSupported = MTLCreateSystemDefaultDevice() != nil;
  }
  return gSupported;
}

+ (instancetype)shared {
  static MetalCompositor* shared = nil;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    if (![MetalCompositor isSupported]) return;
    shared = [[MetalCompositor alloc] init];
    if (!shared) gSupported = NO;
  });
  return shared;
}

- (instancetype)init {
  self = [super init];
  if (!self) return nil;
  _device = MTLCreateSystemDefaultDevice();
  if (!_device) return nil;
  _queue = [_device newCommandQueue];
  CVMetalTextureCacheCreate(kCFAllocatorDefault, nullptr, _device, nullptr, &_cvCache);
  NSError* error = nil;
  id<MTLLibrary> library = [_device newLibraryWithSource:@(kShaderSource) options:nil error:&error];
  if (!library) {
    NSLog(@"Metal: no se pudo compilar el shader: %@", error);
    return nil;
  }
  MTLRenderPipelineDescriptor* descriptor = [MTLRenderPipelineDescriptor new];
  descriptor.vertexFunction = [library newFunctionWithName:@"composeVertex"];
  descriptor.fragmentFunction = [library newFunctionWithName:@"composeFragment"];
  descriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
  _pipeline = [_device newRenderPipelineStateWithDescriptor:descriptor error:&error];
  if (!_pipeline) {
    NSLog(@"Metal: no se pudo crear el pipeline: %@", error);
    return nil;
  }
  MTLSamplerDescriptor* s = [MTLSamplerDescriptor new];
  s.minFilter = MTLSamplerMinMagFilterNearest;
  s.magFilter = MTLSamplerMinMagFilterNearest;
  s.sAddressMode = MTLSamplerAddressModeClampToEdge;
  s.tAddressMode = MTLSamplerAddressModeClampToEdge;
  _sampler = [_device newSamplerStateWithDescriptor:s];
  _linearLut = [self makeLutWithValues:nullptr count:256 floats:YES];
  _srgbLut = [self makeLutWithValues:nullptr count:4096 floats:NO];
  _space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  return self;
}

- (id<MTLTexture>)makeLutWithValues:(const void*)values count:(int)count floats:(BOOL)floats {
  MTLTextureDescriptor* d = [MTLTextureDescriptor
      texture2DDescriptorWithPixelFormat:floats ? MTLPixelFormatR32Float : MTLPixelFormatR8Unorm
                                   width:(NSUInteger)count
                                  height:1
                               mipmapped:NO];
  d.usage = MTLTextureUsageShaderRead;
  d.storageMode = MTLStorageModeShared;
  id<MTLTexture> texture = [_device newTextureWithDescriptor:d];
  if (!texture) return nil;
  if (floats) {
    std::vector<float> table(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) table[static_cast<size_t>(i)] = colormath::srgbToLinearTable()[i];
    [texture replaceRegion:MTLRegionMake2D(0, 0, (NSUInteger)count, 1) mipmapLevel:0
                 withBytes:table.data() bytesPerRow:(NSUInteger)count * sizeof(float)];
  } else {
    std::vector<uint8_t> table(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) table[static_cast<size_t>(i)] = colormath::linearToSrgbTable()[i];
    [texture replaceRegion:MTLRegionMake2D(0, 0, (NSUInteger)count, 1) mipmapLevel:0
                 withBytes:table.data() bytesPerRow:(NSUInteger)count];
  }
  return texture;
}

- (void)dealloc {
  if (_surface) CVPixelBufferRelease(_surface);
  if (_cvCache) CFRelease(_cvCache);
  if (_space) CGColorSpaceRelease(_space);
}

- (BOOL)ensureSurfaceWidth:(int)w height:(int)h {
  if (_surface && _surfaceW == w && _surfaceH == h) return YES;
  if (_surface) {
    CVPixelBufferRelease(_surface);
    _surface = nullptr;
    _target = nil;
  }
  NSDictionary* props = @{
    (__bridge NSString*)kCVPixelBufferIOSurfacePropertiesKey : @{},
    (__bridge NSString*)kCVPixelBufferMetalCompatibilityKey : @YES,
  };
  CVReturn result = CVPixelBufferCreate(kCFAllocatorDefault, (size_t)w, (size_t)h,
                                        kCVPixelFormatType_32BGRA,
                                        (__bridge CFDictionaryRef)props, &_surface);
  if (result != kCVReturnSuccess || !_surface) return NO;
  CVMetalTextureRef cvTexture = nullptr;
  result = CVMetalTextureCacheCreateTextureFromImage(
      kCFAllocatorDefault, _cvCache, _surface, nullptr, MTLPixelFormatBGRA8Unorm, (size_t)w,
      (size_t)h, 0, &cvTexture);
  if (result != kCVReturnSuccess || !cvTexture) {
    CVPixelBufferRelease(_surface);
    _surface = nullptr;
    return NO;
  }
  _target = CVMetalTextureGetTexture(cvTexture);
  CFRelease(cvTexture);
  if (!_target) {
    CVPixelBufferRelease(_surface);
    _surface = nullptr;
    return NO;
  }
  _surfaceW = w;
  _surfaceH = h;
  return YES;
}

- (MTLTextureDescriptor*)targetDescriptor:(int)w height:(int)h {
  MTLTextureDescriptor* d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                              width:(NSUInteger)w
                                                                             height:(NSUInteger)h
                                                                          mipmapped:NO];
  d.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
  d.storageMode = MTLStorageModeShared;
  return d;
}

- (BOOL)prepareLayer:(const Layer*)layer region:(RectI)region size:(MTLSize)size {
  LayerTexture& entry = _layers[layer];
  BOOL rebuild = !entry.texture || entry.width != (int)size.width ||
                 entry.height != (int)size.height || entry.region.x != region.x ||
                 entry.region.y != region.y || entry.region.w != region.w ||
                 entry.region.h != region.h;
  if (rebuild) {
    MTLTextureDescriptor* d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                width:size.width
                                                                               height:size.height
                                                                            mipmapped:NO];
    d.usage = MTLTextureUsageShaderRead;
    d.storageMode = _device.hasUnifiedMemory ? MTLStorageModeShared : MTLStorageModeManaged;
    entry.texture = [_device newTextureWithDescriptor:d];
    if (!entry.texture) return NO;
    entry.region = region;
    entry.width = (int)size.width;
    entry.height = (int)size.height;
    entry.revision = 0;
    entry.uploaded = RectI{};
    entry.valid = false;
  }

  uint64_t revision = layer->pixels().revision();
  if (entry.valid && entry.revision == revision) return YES;
  if (!entry.valid) {
    entry.revision = revision;
    entry.valid = true;
    [self uploadLayer:layer into:&entry region:region dirty:region];
    return YES;
  }
  CFAbsoluteTime q0 = CFAbsoluteTimeGetCurrent();
  RectI dirty = layer->pixels().dirty().intersected(region);
  if (getenv("CSP_METAL_DIRT")) std::fprintf(stderr, "dirty %d,%d %dx%d rev=%llu\n", dirty.x, dirty.y, dirty.w, dirty.h, (unsigned long long)revision);
  entry.revision = revision;
  if (dirty.empty()) return YES;

  CFAbsoluteTime q1 = CFAbsoluteTimeGetCurrent();
  [self uploadLayer:layer into:&entry region:region dirty:dirty];
  if (getenv("CSP_METAL_DIRT"))
    std::fprintf(stderr, "  pre=%.2f post=%.2f ms\n", (q1 - q0) * 1000,
                 (CFAbsoluteTimeGetCurrent() - q1) * 1000);
  return YES;
}

- (BOOL)uploadLayer:(const Layer*)layer into:(LayerTexture*)entry region:(RectI)region dirty:(RectI)dirty {
  size_t bytes = static_cast<size_t>(dirty.w) * dirty.h * 4;
  std::vector<uint8_t> buf(bytes, 0);
  const int tile = TileCanvas::kTile;
  for (int ty = dirty.y / tile; ty <= (dirty.bottom() - 1) / tile; ++ty) {
    for (int tx = dirty.x / tile; tx <= (dirty.right() - 1) / tile; ++tx) {
      const uint8_t* src = layer->pixels().tilePixels(tx, ty);
      if (!src) continue;
      RectI part = RectI{tx * tile, ty * tile, tile, tile}.intersected(dirty);
      for (int y = part.y; y < part.bottom(); ++y) {
        const uint8_t* srow = src + (static_cast<size_t>(y - ty * tile) * tile + (part.x - tx * tile)) * 4;
        uint8_t* drow = buf.data() + (static_cast<size_t>(y - dirty.y) * dirty.w + (part.x - dirty.x)) * 4;
        std::memcpy(drow, srow, static_cast<size_t>(part.w) * 4);
      }
    }
  }
  CFAbsoluteTime r0 = CFAbsoluteTimeGetCurrent();
  _uploadedTiles +=
      ((dirty.w + TileCanvas::kTile - 1) / TileCanvas::kTile) *
      ((dirty.h + TileCanvas::kTile - 1) / TileCanvas::kTile);
  [entry->texture replaceRegion:MTLRegionMake2D(dirty.x - region.x, dirty.y - region.y, dirty.w, dirty.h)
                    mipmapLevel:0
                      withBytes:buf.data()
                    bytesPerRow:static_cast<NSUInteger>(dirty.w) * 4];
  if (getenv("CSP_METAL_DIRT"))
    std::fprintf(stderr, "  replace %.2f ms (%dx%d)\n", (CFAbsoluteTimeGetCurrent() - r0) * 1000, dirty.w, dirty.h);
  // Si la zona subida cubre todo lo sucio se consume; si no, queda para la próxima.
  RectI pending = layer->pixels().dirty();
  bool covered = pending.empty() || (pending.x >= region.x && pending.y >= region.y &&
                                     pending.right() <= region.right() &&
                                     pending.bottom() <= region.bottom());
  if (covered) const_cast<Layer*>(layer)->pixels().resetDirty();
  return YES;
}

- (CGImageRef)createImageForDocument:(const Document&)doc
                              region:(RectI)region
                                outW:(int)outW
                                outH:(int)outH
                             options:(const RenderOptions&)options
                               stats:(MetalStats*)stats {
  if (!_device || region.empty() || outW <= 0 || outH <= 0) return nullptr;
  _uploadedTiles = 0;
  // Si cambió la pila, las entradas pueden apuntar a direcciones recicladas.
  if (doc.structureRevision() != _structure) {
    _layers.clear();
    _structure = doc.structureRevision();
  }
  int count = static_cast<int>(doc.layerCount());
  if (count > kMaxGpuLayers) return nullptr;
  for (int i = 0; i < count; ++i) {
    const Layer& layer = doc.layer(i);
    if (layer.hasMask()) return nullptr;  // reserva en CPU por ahora
  }
  if (![self ensureSurfaceWidth:outW height:outH]) return nullptr;

  std::vector<const Layer*> visible;
  std::vector<LayerParams> params;
  for (int i = 0; i < count; ++i) {
    const Layer& layer = doc.layer(i);
    const LayerProps& props = layer.props();
    if (!props.visible || props.opacity <= 0.0005f) continue;
    visible.push_back(&layer);
    params.push_back(LayerParams{static_cast<uint32_t>(props.blend), props.opacity, 0, 0});
    if (visible.size() >= kMaxGpuLayers) break;
  }

  CFAbsoluteTime t0 = CFAbsoluteTimeGetCurrent();
  MTLSize size = MTLSizeMake((NSUInteger)region.w, (NSUInteger)region.h, 1);
  for (const Layer* layer : visible) {
    if (![self prepareLayer:layer region:region size:size]) return nullptr;
  }
  CFAbsoluteTime t1 = CFAbsoluteTimeGetCurrent();

  // Poda de texturas de capas que ya no están.
  for (auto it = _layers.begin(); it != _layers.end();) {
    bool present = std::find(visible.begin(), visible.end(), it->first) != visible.end();
    if (present)
      ++it;
    else
      it = _layers.erase(it);
  }

  CompUniforms u{};
  u.originX = region.x;
  u.originY = region.y;
  u.docW = doc.width();
  u.docH = doc.height();
  u.outW = outW;
  u.outH = outH;
  u.layerCount = static_cast<int>(visible.size());
  u.checkerSize = std::max(2, options.checkerSize);
  u.checkerboard = options.checkerboard ? 1 : 0;
  u.drawBorder = options.drawBorder ? 1 : 0;
  u.regionW = region.w;
  u.regionH = region.h;
  u.scale = static_cast<float>(outH) / static_cast<float>(region.h);
  u.paper[0] = options.paper.r / 255.0f;
  u.paper[1] = options.paper.g / 255.0f;
  u.paper[2] = options.paper.b / 255.0f;
  u.paper[3] = 1.0f;
  u.checkerLight[0] = options.checkerLight.r / 255.0f;
  u.checkerLight[1] = options.checkerLight.g / 255.0f;
  u.checkerLight[2] = options.checkerLight.b / 255.0f;
  u.checkerLight[3] = 1.0f;
  u.checkerDark[0] = options.checkerDark.r / 255.0f;
  u.checkerDark[1] = options.checkerDark.g / 255.0f;
  u.checkerDark[2] = options.checkerDark.b / 255.0f;
  u.checkerDark[3] = 1.0f;
  u.workspace[0] = options.workspace.r / 255.0f;
  u.workspace[1] = options.workspace.g / 255.0f;
  u.workspace[2] = options.workspace.b / 255.0f;
  u.workspace[3] = 1.0f;
  u.border[0] = options.border.r / 255.0f;
  u.border[1] = options.border.g / 255.0f;
  u.border[2] = options.border.b / 255.0f;
  u.border[3] = options.border.a / 255.0f;
  u.dotSpacing = options.workspaceDots ? options.dotSpacing : 0.0f;
  u.dotRadius = std::max(0.5f, options.dotRadius);
  u.dotColor[0] = options.dot.r / 255.0f;
  u.dotColor[1] = options.dot.g / 255.0f;
  u.dotColor[2] = options.dot.b / 255.0f;
  u.dotColor[3] = 1.0f;

  CFAbsoluteTime e0 = CFAbsoluteTimeGetCurrent();
  MTLRenderPassDescriptor* pass = [MTLRenderPassDescriptor renderPassDescriptor];
  pass.colorAttachments[0].texture = _target;
  pass.colorAttachments[0].loadAction = MTLLoadActionDontCare;
  pass.colorAttachments[0].storeAction = MTLStoreActionStore;

  id<MTLCommandBuffer> cb = [_queue commandBuffer];
  id<MTLRenderCommandEncoder> enc = [cb renderCommandEncoderWithDescriptor:pass];
  [enc setRenderPipelineState:_pipeline];
  [enc setFragmentBytes:&u length:sizeof(u) atIndex:0];
  if (!params.empty())
    [enc setFragmentBytes:params.data() length:params.size() * sizeof(LayerParams) atIndex:1];
  for (size_t i = 0; i < visible.size(); ++i)
    [enc setFragmentTexture:_layers[visible[i]].texture atIndex:i];
  [enc setFragmentTexture:_linearLut atIndex:16];
  [enc setFragmentTexture:_srgbLut atIndex:17];
  [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [enc endEncoding];
  CFAbsoluteTime e1 = CFAbsoluteTimeGetCurrent();
  [cb commit];
  [cb waitUntilCompleted];
  CFAbsoluteTime t2 = CFAbsoluteTimeGetCurrent();

  if (stats) {
    stats->layers = static_cast<int>(visible.size());
    stats->uploadedTiles = _uploadedTiles;
    if (cb.GPUStartTime > 0)
      stats->gpuMs = (cb.GPUEndTime - cb.GPUStartTime) * 1000.0;
  }
  if (cb.error) return nullptr;

  CVPixelBufferLockBaseAddress(_surface, 0);
  CFAbsoluteTime t3 = CFAbsoluteTimeGetCurrent();
  size_t bytesPerRow = CVPixelBufferGetBytesPerRow(_surface);
  PixelHolder* holder = new PixelHolder{_surface};
  CVPixelBufferRetain(_surface);
  CGDataProviderRef provider = CGDataProviderCreateWithData(
      holder, CVPixelBufferGetBaseAddress(_surface), bytesPerRow * (size_t)outH,
      releasePixelHolder);
  if (!provider) {
    releasePixelHolder(holder, nullptr, 0);
    return nullptr;
  }
  CGImageRef image = CGImageCreate((size_t)outW, (size_t)outH, 8, 32, bytesPerRow, _space,
                                   kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little,
                                   provider, nullptr, false, kCGRenderingIntentDefault);
  CGDataProviderRelease(provider);
  if (getenv("CSP_METAL_PROF"))
    std::fprintf(stderr, "prof prep=%.1f enc=%.1f gpu=%.1f lock=%.1f img=%.1f ms\n", (t1 - t0) * 1000, (e1 - e0) * 1000,
                 (t2 - t1) * 1000, (t3 - t2) * 1000, (CFAbsoluteTimeGetCurrent() - t3) * 1000);
  return image;
}

@end
