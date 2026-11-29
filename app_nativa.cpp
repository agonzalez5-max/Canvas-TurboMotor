// app_nativa.cpp — Motor de lienzo nativo (clean-room) con SDL2.
// Ventana real e interactiva, lienzo por baldosas (256px) + mipmaps/LOD,
// pincel con dinámica, herramientas, undo, paleta y exportación PNG.
//
// Mapeo al material estudiado: TiledCanvas~Canvas · stamp~BrushDraw · Stroke~BrushPlot
//              Dynamics~BrushParameterEffector · Undo~DoCommand/UndoModel
// Compilar: clang++ -std=c++17 -O2 -I/opt/homebrew/include -L/opt/homebrew/lib -lSDL2 -o app_nativa app_nativa.cpp

#include <SDL2/SDL.h>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <map>
#include <array>
#include <string>
#include <fstream>
#include <algorithm>
#include <cstdio>

static constexpr int TILE = 256;

// ============================== escritor PNG ==============================
static uint32_t g_crc[256];
static void crcInit(){ for(uint32_t i=0;i<256;i++){uint32_t c=i;for(int k=0;k<8;k++)c=(c&1)?0xEDB88320u^(c>>1):c>>1;g_crc[i]=c;} }
static uint32_t crc32(const uint8_t* d,size_t n){uint32_t c=0xFFFFFFFFu;for(size_t i=0;i<n;i++)c=g_crc[(c^d[i])&0xFF]^(c>>8);return c^0xFFFFFFFFu;}
static uint32_t adler32(const uint8_t* d,size_t n){uint32_t a=1,b=0;for(size_t i=0;i<n;i++){a=(a+d[i])%65521;b=(b+a)%65521;}return (b<<16)|a;}
static void putBE(std::vector<uint8_t>& v,uint32_t x){v.push_back(x>>24);v.push_back(x>>16);v.push_back(x>>8);v.push_back(x);}
static void writePng(const std::string& p,int w,int h,const uint8_t* rgba){
  if(!g_crc[0]&&!g_crc[1])crcInit(); crcInit();
  std::vector<uint8_t> raw; raw.reserve((size_t)h*(w*4+1));
  for(int y=0;y<h;y++){raw.push_back(0);for(int x=0;x<w;x++){const uint8_t* q=rgba+((size_t)y*w+x)*4;raw.push_back(q[0]);raw.push_back(q[1]);raw.push_back(q[2]);raw.push_back(q[3]);}}
  std::vector<uint8_t> z; z.push_back(0x78);z.push_back(0x01);
  size_t off=0; while(off<raw.size()){size_t len=std::min<size_t>(raw.size()-off,65535u);bool fin=(off+len==raw.size());z.push_back(fin?1:0);uint16_t l=(uint16_t)len,nl=(uint16_t)(~l);z.push_back(l&0xFF);z.push_back(l>>8);z.push_back(nl&0xFF);z.push_back(nl>>8);z.insert(z.end(),raw.begin()+off,raw.begin()+off+len);off+=len;}
  putBE(z,adler32(raw.data(),raw.size()));
  std::vector<uint8_t> out; const uint8_t sig[8]={137,80,78,71,13,10,26,10}; out.insert(out.end(),sig,sig+8);
  auto chunk=[&](const char t[4],const std::vector<uint8_t>& d){putBE(out,d.size());for(int i=0;i<4;i++)out.push_back(t[i]);out.insert(out.end(),d.begin(),d.end());std::vector<uint8_t> c;for(int i=0;i<4;i++)c.push_back(t[i]);c.insert(c.end(),d.begin(),d.end());putBE(out,crc32(c.data(),c.size()));};
  std::vector<uint8_t> ihdr; putBE(ihdr,w);putBE(ihdr,h);ihdr.push_back(8);ihdr.push_back(6);ihdr.push_back(0);ihdr.push_back(0);ihdr.push_back(0); chunk("IHDR",ihdr); chunk("IDAT",z); chunk("IEND",{});
  std::ofstream f(p,std::ios::binary); f.write((const char*)out.data(),out.size());
}

// ============================== lienzo por baldosas ==============================
struct Color{ uint8_t r=0,g=0,b=0,a=0; };
using Tile = std::array<uint8_t, TILE*TILE*4>;
struct TiledCanvas{
  int w,h; std::map<std::pair<int,int>,Tile> tiles;
  TiledCanvas(int w_,int h_):w(w_),h(h_){}
  Color get(int x,int y)const{
    if(x<0||y<0||x>=w||y>=h)return{};
    auto it=tiles.find({x/TILE,y/TILE}); if(it==tiles.end())return{};
    const uint8_t* p=&it->second[((y%TILE)*TILE+(x%TILE))*4]; return{p[0],p[1],p[2],p[3]};
  }
  void set(int x,int y,Color c){
    if(x<0||y<0||x>=w||y>=h)return;
    uint8_t* p=&tiles[{x/TILE,y/TILE}][((y%TILE)*TILE+(x%TILE))*4];
    p[0]=c.r;p[1]=c.g;p[2]=c.b;p[3]=c.a;
  }
  int tileCount()const{return (int)tiles.size();}
};

// composición de tiles -> framebuffer RGBA (fondo blanco)
static void composite(const TiledCanvas& cv,std::vector<uint8_t>& out){
  out.assign((size_t)cv.w*cv.h*4,255);
  for(const auto& kv:cv.tiles){
    int tx=kv.first.first,ty=kv.first.second;
    for(int yy=0;yy<TILE;yy++)for(int xx=0;xx<TILE;xx++){
      int gx=tx*TILE+xx,gy=ty*TILE+yy; if(gx>=cv.w||gy>=cv.h)continue;
      const uint8_t* s=&kv.second[(yy*TILE+xx)*4];
      float sa=s[3]/255.f, da=1.f, oa=sa+da*(1-sa);
      if(oa<=0)continue;
      uint8_t* d=&out[((size_t)gy*cv.w+gx)*4];
      d[0]=(uint8_t)((s[0]*sa+255.f*da*(1-sa))/oa+0.5f);
      d[1]=(uint8_t)((s[1]*sa+255.f*da*(1-sa))/oa+0.5f);
      d[2]=(uint8_t)((s[2]*sa+255.f*da*(1-sa))/oa+0.5f);
    }
  }
}
// mipmap: downsample 2x (promedio), usado para zoom-out (LOD)
static void downsample(const uint8_t* src,int w,int h,std::vector<uint8_t>& out){
  int mw=w/2,mh=h/2; out.assign((size_t)mw*mh*4,255);
  for(int y=0;y<mh;y++)for(int x=0;x<mw;x++){
    int R=0,G=0,B=0; int x0=x*2,y0=y*2;
    for(int dy=0;dy<2;dy++)for(int dx=0;dx<2;dx++){const uint8_t* p=src+((size_t)(y0+dy)*w+(x0+dx))*4;R+=p[0];G+=p[1];B+=p[2];}
    uint8_t* d=&out[((size_t)y*mw+x)*4]; d[0]=R/4;d[1]=G/4;d[2]=B/4;d[3]=255;
  }
}

// ============================== mezcla ==============================
enum Blend{ NORMAL, MULTIPLY, SCREEN, GRAYSCALE, ERASE };
static Color blendOver(Color dst,float sr,float sg,float sb,float sa,Blend mode){
  float dr=dst.r/255.f,dg=dst.g/255.f,db=dst.b/255.f,da=dst.a/255.f;
  if(mode==MULTIPLY){sr*=dr;sg*=dg;sb*=db;}
  else if(mode==SCREEN){sr=1-(1-sr)*(1-dr);sg=1-(1-sg)*(1-dg);sb=1-(1-sb)*(1-db);}
  else if(mode==GRAYSCALE){float g=.299f*sr+.587f*sg+.114f*sb;sr=sg=sb=g;}
  else if(mode==ERASE){float oa=da*(1-sa);return oa<=0?Color{}:Color{(uint8_t)(dr*255+.5f),(uint8_t)(dg*255+.5f),(uint8_t)(db*255+.5f),(uint8_t)(oa*255+.5f)};}
  float oa=sa+da*(1-sa); if(oa<=0)return{};
  return Color{(uint8_t)((sr*sa+dr*da*(1-sa))/oa*255+.5f),(uint8_t)((sg*sa+dg*da*(1-sa))/oa*255+.5f),(uint8_t)((sb*sa+db*da*(1-sa))/oa*255+.5f),(uint8_t)(oa*255+.5f)};
}
static float tipAlpha(float d,float hardness){ if(d>=1)return 0; if(d<=hardness)return 1; float t=(d-hardness)/(1-hardness); return 1-t*t*(3-2*t); }

struct Brush{ float radius=22,hardness=.55f,opacity=1,spacing=.25f,sizePressure=.6f,speedSpacing=.05f; Color color{30,90,220,255}; Blend mode=NORMAL; };

static void stamp(TiledCanvas& cv,const Brush& b,float x,float y,float pressure,float size){
  float op=b.opacity*(1-0.5f*(1-pressure));
  int x0=(int)floorf(x-size),x1=(int)ceilf(x+size),y0=(int)floorf(y-size),y1=(int)ceilf(y+size);
  for(int py=y0;py<=y1;py++)for(int px=x0;px<=x1;px++){
    float dx=px-x,dy=py-y; float d=sqrtf(dx*dx+dy*dy)/size;
    float a=tipAlpha(d,b.hardness)*op; if(a<=0)continue;
    Color dst=cv.get(px,py);
    cv.set(px,py,blendOver(dst,b.color.r/255.f,b.color.g/255.f,b.color.b/255.f,a,b.mode));
  }
}

// ============================== undo ==============================
struct UndoStep{ int x,y,w,h; std::vector<uint8_t> px; };
struct UndoStack{ std::vector<UndoStep> st; int limit=200;
  void snapshot(TiledCanvas& cv,int x,int y,int w,int h){ UndoStep s{x,y,w,h,{}}; s.px.reserve((size_t)w*h*4); for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++){Color c=cv.get(xx,yy);s.px.push_back(c.r);s.px.push_back(c.g);s.px.push_back(c.b);s.px.push_back(c.a);} st.push_back(std::move(s)); if((int)st.size()>limit)st.erase(st.begin()); }
  bool undo(TiledCanvas& cv){ if(st.empty())return false; UndoStep& s=st.back(); size_t k=0; for(int yy=s.y;yy<s.y+s.h;yy++)for(int xx=s.x;xx<s.x+s.w;xx++){cv.set(xx,yy,{s.px[k],s.px[k+1],s.px[k+2],s.px[k+3]});k+=4;} st.pop_back(); return true; }
};

// ============================== app SDL2 ==============================
static void renderPalette(SDL_Surface* scr){
  static const uint32_t pal[10]={0x000000,0xffffff,0xe6194b,0x3cb44b,0xffe119,0x4363d8,0xf58231,0x911eb4,0x46f0f0,0xf032e6};
  SDL_Rect r{8,8,26,26};
  for(int i=0;i<10;i++){ SDL_FillRect(scr,&r,SDL_MapRGB(scr->format,(pal[i]>>16)&255,(pal[i]>>8)&255,pal[i]&255)); r.x+=30; }
}

int main(int argc,char** argv){
  (void)argc;(void)argv;
  const int W=1280,H=800;
  if(SDL_Init(SDL_INIT_VIDEO)<0){fprintf(stderr,"SDL_Init: %s\n",SDL_GetError());return 1;}
  SDL_Window* win=SDL_CreateWindow("Motor de lienzo (clean-room) — B=pincel E=borrador L=línea F=relleno | 1-0=color | rueda=zoom | Ctrl+Z=undo | S=exportar PNG | Q=salir",
    SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_SHOWN);
  if(!win){fprintf(stderr,"SDL_CreateWindow: %s\n",SDL_GetError());SDL_Quit();return 1;}
  SDL_Surface* scr=SDL_GetWindowSurface(win);

  TiledCanvas cv(1000,700); UndoStack undo;
  Brush brush;
  float zoom=1.0f; int panX=0,panY=0;
  bool drawing=false,erasing=false,lining=false,filling=false;
  int sx=0,sy=0;
  std::vector<std::pair<float,float>> strokePts;
  int curColorIdx=2; // azul por defecto
  const uint32_t palette[10]={0x000000,0xffffff,0xe6194b,0x3cb44b,0xffe119,0x4363d8,0xf58231,0x911eb4,0x46f0f0,0xf032e6};
  brush.color={0x43,0x63,0xd8,255};

  SDL_Surface* canvasSurf=SDL_CreateRGBSurfaceWithFormat(0,cv.w,cv.h,32,SDL_PIXELFORMAT_RGBA32);
  std::vector<uint8_t> fb; composite(cv,fb);

  auto renderToSurface=[&](SDL_Surface* s){
    const uint8_t* src=fb.data(); int sw=cv.w,sh=cv.h; std::vector<uint8_t> mip;
    if(zoom<0.7f){ downsample(fb.data(),cv.w,cv.h,mip); src=mip.data(); sw=cv.w/2; sh=cv.h/2; }
    SDL_LockSurface(s);
    uint32_t* px=(uint32_t*)s->pixels; int pitch=s->pitch/4;
    for(int y=0;y<sh;y++)for(int x=0;x<sw;x++){ const uint8_t* p=src+((size_t)y*sw+x)*4; px[y*pitch+x]=SDL_MapRGBA(s->format,p[0],p[1],p[2],p[3]); }
    SDL_UnlockSurface(s);
  };
  auto render=[&](){
    renderToSurface(canvasSurf);
    SDL_FillRect(scr,nullptr,SDL_MapRGB(scr->format,20,20,28));
    SDL_Rect dst{panX,panY,(int)(cv.w*zoom),(int)(cv.h*zoom)};
    SDL_BlitScaled(canvasSurf,nullptr,scr,&dst);
    renderPalette(scr);
    char t[128]; snprintf(t,sizeof t,"Herramienta:%s  Color:%d  Tiles:%d  Zoom:%d%%",erasing?"Borrador":lining?"Línea":filling?"Relleno":"Pincel",curColorIdx,cv.tileCount(),(int)(zoom*100));
    SDL_SetWindowTitle(win,t);
    SDL_UpdateWindowSurface(win);
  };
  render();

  auto flush=[&](){ composite(cv,fb); render(); };

  SDL_Event e; bool run=true;
  while(run){
    while(SDL_PollEvent(&e)){
      if(e.type==SDL_QUIT)run=false;
      else if(e.type==SDL_MOUSEWHEEL){
        float nz=zoom*(e.wheel.y>0?1.15f:0.87f); zoom=std::max(.2f,std::min(4.f,nz)); render();
      }
      else if(e.type==SDL_KEYDOWN){
        switch(e.key.keysym.sym){
          case SDLK_q: run=false; break;
          case SDLK_b: erasing=lining=filling=false; brush.mode=NORMAL; break;
          case SDLK_e: erasing=true;lining=filling=false; brush.mode=ERASE; break;
          case SDLK_l: lining=true;erasing=filling=false; brush.mode=NORMAL; break;
          case SDLK_f: filling=true;erasing=lining=false; brush.mode=NORMAL; break;
          case SDLK_s: { std::vector<uint8_t> png; composite(cv,png); writePng("dibujo.png",cv.w,cv.h,png.data()); SDL_SetWindowTitle(win,"exportado dibujo.png"); }
            break;
          case SDLK_z: if(e.key.keysym.mod&KMOD_CTRL){undo.undo(cv);flush();} break;
          case SDLK_c: { undo.snapshot(cv,0,0,cv.w,cv.h); cv.tiles.clear(); flush(); } break;
          default: if(e.key.keysym.sym>=SDLK_0&&e.key.keysym.sym<=SDLK_9){ int i=e.key.keysym.sym==SDLK_0?9:e.key.keysym.sym-SDLK_1; curColorIdx=i; uint32_t c=palette[i]; brush.color={(uint8_t)((c>>16)&255),(uint8_t)((c>>8)&255),(uint8_t)(c&255),255}; brush.mode=erasing?ERASE:NORMAL; }
        }
        render();
      }
      else if(e.type==SDL_MOUSEBUTTONDOWN){
        int mx=e.button.x,my=e.button.y;
        int cx=(int)((mx-panX)/zoom), cy=(int)((my-panY)/zoom);
        if(e.button.button==SDL_BUTTON_LEFT){
          if(filling){
            // flood fill (BFS)
            Color target=cv.get(cx,cy); Color fill=brush.color; fill.a=255;
            if(!(target.r==fill.r&&target.g==fill.g&&target.b==fill.b)){
              undo.snapshot(cv,0,0,cv.w,cv.h);
              std::vector<std::pair<int,int>> q{{cx,cy}}; std::vector<uint8_t> seen((size_t)cv.w*cv.h,0); seen[(size_t)cy*cv.w+cx]=1;
              auto match=[&](int x,int y){Color c=cv.get(x,y);return abs(c.r-target.r)<16&&abs(c.g-target.g)<16&&abs(c.b-target.b)<16&&abs(c.a-target.a)<16;};
              while(!q.empty()){auto p=q.back();q.pop_back();if(!match(p.first,p.second))continue;cv.set(p.first,p.second,fill);
                int xx=p.first,yy=p.second; if(xx>0&&!seen[(size_t)yy*cv.w+xx-1]){seen[(size_t)yy*cv.w+xx-1]=1;q.push_back({xx-1,yy});} if(xx<cv.w-1&&!seen[(size_t)yy*cv.w+xx+1]){seen[(size_t)yy*cv.w+xx+1]=1;q.push_back({xx+1,yy});} if(yy>0&&!seen[(size_t)(yy-1)*cv.w+xx]){seen[(size_t)(yy-1)*cv.w+xx]=1;q.push_back({xx,yy-1});} if(yy<cv.h-1&&!seen[(size_t)(yy+1)*cv.w+xx]){seen[(size_t)(yy+1)*cv.w+xx]=1;q.push_back({xx,yy+1});}
              }
              flush();
            }
          } else if(lining){ sx=cx;sy=cy; drawing=true; }
          else { drawing=true; strokePts.clear(); strokePts.push_back({cx,cy}); int r=(int)brush.radius+2; undo.snapshot(cv,cx-r,cy-r,2*r,2*r); stamp(cv,brush,cx,cy,.8f,brush.radius); flush(); }
        }
      }
      else if(e.type==SDL_MOUSEMOTION){
        if(!drawing)continue;
        int mx=e.motion.x,my=e.motion.y;
        int cx=(int)((mx-panX)/zoom), cy=(int)((my-panY)/zoom);
        if(lining){
          // previsualizar línea: no hay buffer; dibujamos directo
        } else {
          strokePts.push_back({cx,cy});
          float seg=sqrtf((cx-strokePts[strokePts.size()-2].first)*(cx-strokePts[strokePts.size()-2].first)+(cy-strokePts[strokePts.size()-2].second)*(cy-strokePts[strokePts.size()-2].second));
          float sp=brush.spacing*2*brush.radius*(1+brush.speedSpacing*seg); if(sp<1)sp=1;
          // estampar en el último punto con tamaño según presión simulada
          float pressure=std::max(.2f,1.f-0.3f*std::min(1.f,seg/30.f)); // más rápido = menos presión
          float size=brush.radius*(1-brush.sizePressure*(1-pressure));
          stamp(cv,brush,cx,cy,pressure,size);
          flush();
        }
      }
      else if(e.type==SDL_MOUSEBUTTONUP){
        if(e.button.button==SDL_BUTTON_LEFT&&drawing){
          drawing=false;
          if(lining){
            int mx=e.button.x,my=e.button.y; int ex=(int)((mx-panX)/zoom),ey=(int)((my-panY)/zoom);
            float n=std::max(2.f,(float)ceil(sqrtf((ex-sx)*(ex-sx)+(ey-sy)*(ey-sy))/std::max(1.f,brush.radius*.5f)));
            int r=(int)brush.radius+2; undo.snapshot(cv,std::min(sx,ex)-r,std::min(sy,ey)-r,abs(ex-sx)+2*r,abs(ey-sy)+2*r);
            for(int i=0;i<=n;i++){float t=i/n; stamp(cv,brush,sx+(ex-sx)*t,sy+(ey-sy)*t,.8f,brush.radius);}
            flush();
          }
        }
      }
    }
    SDL_Delay(8);
  }
  SDL_FreeSurface(canvasSurf); SDL_DestroyWindow(win); SDL_Quit(); return 0;
}
