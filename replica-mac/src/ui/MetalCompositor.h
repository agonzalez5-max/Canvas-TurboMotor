// MetalCompositor.h — composición del documento en GPU con salida a CGImage.
// No lee píxeles de la GPU: renderiza a una superficie IOSurface y la envuelve.
#pragma once

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include "core/CanvasRenderer.h"
#include "core/Document.h"

struct MetalStats {
  double gpuMs = 0.0;
  int layers = 0;
  int uploadedTiles = 0;
};

// Máximo de capas visibles que compone el shader.
static const int MetalCompositorMaxLayers = 16;

@interface MetalCompositor : NSObject

+ (BOOL)isSupported;
// nil si no hay dispositivo o fallan los pipelines.
+ (instancetype)shared;

// Compone `region` a outW×outH. Devuelve una imagen +1 que el llamador libera,
// o nullptr si no se puede (el llamador debe usar la reserva en CPU).
- (CGImageRef)createImageForDocument:(const Document&)doc
                              region:(RectI)region
                                outW:(int)outW
                                outH:(int)outH
                             options:(const RenderOptions&)options
                               stats:(MetalStats*)stats;

@end
