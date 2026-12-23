#include "../Main/StdAfx.h"
namespace NGfx { unsigned BlockingReadbackCountForDiagnostics(); }
#include <cstdint>
#include <cstring>
#include <new>
#if !defined(_WIN32)
#include <sys/mman.h>
#endif
#undef for
#include "../Game/Platform.h"
#include "../Main/Gfx.h"
#include "../Main/GfxBuffers.h"
#include "../Main/BgfxBackend.h"
#include "../Main/GfxRender.h"
#include "../Main/GfxShaders.h"
#include "../Misc/2DArray.h"
#include "../Misc/RandomGen.h"
#include <cstdio>
#include "../Main/VectorFonts.h"
#include "../Main/GfxUtils.h"
#include "../Main/SWTexture.h"
#include "../Main/2DSceneSW.h"
#include "../Main/Interface.h"
#include "../Main/UICommCtrls.h"
#include "../Main/GView.h"
#include "../Main/UIWrap.h"
#include "../DBFormat/DataFormat.h"
#include "../Main/GInit.h"
#include "../Main/GSceneInternal.h"
#include "../Main/GGeometry.h"
#include "../Main/GMaterial.h"
#include "../Main/GRenderLight.h"
#include "../Main/GLightmapCalc.h"
#include "../Main/GShadowMap.h"
#include "../Main/GRenderExecute.h"
#include "../Main/Transform.h"
#include "../MiscDll/Commands.h"
#include "../Main/DisplayLayout.h"
#include "../Main/GDecal.h"
#include "../Main/GDecalInfo.h"
#include "../FileIO/Streams.h"
#include <SDL3/SDL.h>
#include <bgfx/bgfx.h>
#include "FrameProfiler.h"

namespace {
// Exercise the existing scene pass without running unrelated lighting passes
// over the deliberately seeded stencil buffer. No production diagnostic API.
struct SelectionPassAccess {
  using Member=void (NGScene::CGScene::*)(CTransformStack*,NGfx::CRenderContext*,const NGScene::SGroupSelect&);
  friend Member SelectionPass(SelectionPassAccess);
};
template<SelectionPassAccess::Member member> struct SelectionPassFriend {
  friend SelectionPassAccess::Member SelectionPass(SelectionPassAccess) { return member; }
};
template struct SelectionPassFriend<&NGScene::CGScene::DrawSelection>;
class SelectionMeshNode: public CPtrFuncBase<NGScene::CObjectInfo> {
  void Recalc() override {}
public:
  explicit SelectionMeshNode(NGScene::CObjectInfo* mesh) { pValue=mesh; }
};
class FixtureModelDraw : public NUI::CModelDraw {
public:
  void Seed() { pModel=new NDb::CModel;pRender=new CVersioningBase;bParentScene=true; }
  bool HasRender() const { return IsValid(pRender); }
};
bool CheckScrolledModelClip(NUI::CWindow* root) {
  CObj<NUI::CWindow> viewport=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(80,60),NUI::SPoint(200,120)));
  CObj<NUI::CWindow> icon=new NUI::CWindow(NUI::SWindowInfo(viewport,NUI::SPoint(20,20),NUI::SPoint(100,50)));
  CObj<FixtureModelDraw> draw=new FixtureModelDraw;
  draw->SetWindow(NUI::SRect(0,0,100,50));
  for(const auto& position:{NUI::SPoint(20,-80),NUI::SPoint(20,121),NUI::SPoint(-101,20),NUI::SPoint(201,20)}) {
    icon->SetPosition(position);draw->Seed();draw->Draw(icon,0,nullptr);
    if(draw->HasRender())return false;
  }
  // An icon crossing either edge is still drawn and clipped normally.
  for(const auto& position:{NUI::SPoint(20,-10),NUI::SPoint(20,110),NUI::SPoint(20,20)}) {
    icon->SetPosition(position);draw->Seed();draw->Draw(icon,0,nullptr);
    if(!draw->HasRender())return false;
  }
  return true;
}
class FixtureSWTexture : public CPtrFuncBase<NGScene::CSWTextureData> {
  void Recalc() override {}
public:
  explicit FixtureSWTexture(NGScene::CSWTextureData* data) { pValue=data; }
};
int RunTerrainHD(const char* packDir) {
  using namespace NGScene;
  NGfx::SRenderTargetsInfo renderTargets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),renderTargets))return 169;
  NGScene::AddResourceDir(packDir);
  NGScene::RunResourceLoadingThread();
  // Exercise native atlas loading, both DXT keys and rectangular mip chains.
  for(int id:{1970,1971,1970|0x01000000,1971|0x01000000}) {
    CObj<CSWTexture> source=new CSWTexture;
    source->SetKey(id);source->SetLogicalSize(256,64);
    while(!source->IsReady())SDL_Delay(1);
    auto* d=source->GetValue();
    if(d->GetXSize()!=1024 || d->GetYSize()!=256 || d->texelScaleX!=4 || d->texelScaleY!=4 ||
       d->mips.size()!=9 || d->mips.back().GetXSize()!=4 || d->mips.back().GetYSize()!=1) return 170;
  }
  for(int id:{3242,6286,1906})for(int alias:{0,0x01000000}) {
    const int logical=id==1906?256:512,physical=logical*4;
    CObj<CSWTexture> source=new CSWTexture;
    source->SetKey(id|alias);source->SetLogicalSize(logical,logical);
    while(!source->IsReady())SDL_Delay(1);
    auto* d=source->GetValue();
    if(d->GetXSize()!=physical || d->GetYSize()!=physical ||
       d->texelScaleX!=4 || d->texelScaleY!=4 ||
       d->mips.size()!=(id==1906?11:12) || d->mips.back().GetXSize()!=1) return 175;
    if(id==1906) {
      int transparent=0,visible=0;
      for(int y=0;y<physical;++y)for(int x=0;x<physical;++x) {
        const auto& p=d->mips[0][y][x];
        transparent+=p.a==0;visible+=p.a>127;
        if(p.r>p.a || p.g>p.a || p.b>p.a)return 176;
      }
      if(transparent<physical*physical/2 || visible==0)return 177;
    }
  }
  CObj<CSWTextureData> hd=new CSWTextureData;
  hd->texelScaleX=hd->texelScaleY=4;hd->mips.resize(1);hd->mips[0].SetSizes(1024,256);
  for(int y=0;y<256;++y)for(int x=0;x<1024;++x)
    hd->mips[0][y][x]=NGfx::SPixel8888(20+50*(x/256),y/2,(x%256)/2,255);
  CObj<CSWTextureData> original=new CSWTextureData;
  original->mips.resize(1);original->mips[0].SetSizes(64,64);
  for(int y=0;y<64;++y)for(int x=0;x<64;++x)original->mips[0][y][x]=NGfx::SPixel8888(220,x*2,y*2,255);
  CObj<CSWTextureData> mask=new CSWTextureData;
  mask->mips.resize(1);mask->mips[0].SetSizes(64,64);
  for(int y=0;y<64;++y)for(int x=0;x<64;++x)mask->mips[0][y][x]=NGfx::SPixel8888(255,255,255,255);
  CObj<FixtureSWTexture> h=new FixtureSWTexture(hd),o=new FixtureSWTexture(original),m=new FixtureSWTexture(mask);
  CPtr<ISW2DScene> scene=Make2DSWScene();
  for(int variant=0;variant<4;++variant) {
    CSWRectLayout layout;
    layout.AddRect((variant%2)*64,(variant/2)*64,
      CSWRectLayout::STextureCoord(CTRect<short>(variant*64,0,(variant+1)*64,64),
                                 CSWRectLayout::ERectOrient(variant)),
      CSWRectLayout::STextureCoord(CTRect<short>(0,0,64,64)));
    scene->CreateRects(h,m,new CCSWRectLayout(layout));
  }
  CSWRectLayout fallback;
  fallback.AddRect(128,0,CSWRectLayout::STextureCoord(CTRect<short>(0,0,64,64)));
  scene->CreateRects(o,new CCSWRectLayout(fallback));
  // Same logical scene at old and HD density; all output pixels must be covered.
  for(int density:{1,4}) {
    CObj<NGfx::CTexture> target=NGfx::MakeTexture(256*density,256*density,5,
      NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
    scene->Draw(target,CTPoint<int>(256,256));
    NGfx::CTextureLock<NGfx::SPixel8888> pixels(target,0,NGfx::INPLACE);
    for(int variant=0;variant<4;++variant) {
      const auto& pixel=pixels[(variant/2*64+32)*density][(variant%2*64+32)*density];
      if(abs(int(pixel.r)-(20+50*variant))>2 || abs(int(pixel.g)-64)>4 || abs(int(pixel.b)-64)>4) {
        fprintf(stderr,"terrain center density=%d variant=%d rgb=%d,%d,%d\n",density,variant,pixel.r,pixel.g,pixel.b);return 171;
      }
      // Off-centre coordinates prove each quarter turn retained the original scale.
      const auto& q=pixels[(variant/2*64+16)*density][(variant%2*64+8)*density];
      const int expectedG[]={32,16,96,112},expectedB[]={16,96,112,32};
      if(abs(int(q.g)-expectedG[variant])>5 || abs(int(q.b)-expectedB[variant])>5) {
        fprintf(stderr,"terrain rotation density=%d variant=%d gb=%d,%d expected=%d,%d\n",density,variant,q.g,q.b,expectedG[variant],expectedB[variant]);return 172;
      }
    }
    const auto& f=pixels[32*density][160*density];
    if(f.r!=220 || abs(int(f.g)-64)>2 || abs(int(f.b)-64)>2)return 173;
    // A sub-texel detail survives at density four instead of collapsing to 64px.
    if(density==4) {
      const auto& a=pixels[32][32];const auto& b=pixels[32][36];
      if(abs(int(b.b)-int(a.b))<1)return 174;
    }
  }
  // An original-size spot with an HD alpha mask must map the whole mask,
  // including when the bump compositor uses this same path.
  CObj<CSWTextureData> alpha=new CSWTextureData;
  alpha->mips.resize(1);alpha->mips[0].SetSizes(256,256);
  for(int y=0;y<256;++y)for(int x=0;x<256;++x)
    alpha->mips[0][y][x]=NGfx::SPixel8888(0,0,0,x<128?255:0);
  CObj<FixtureSWTexture> a=new FixtureSWTexture(alpha);
  CPtr<ISW2DScene> spots=Make2DSWScene();
  CObj<CSWTextureData> black=new CSWTextureData;
  black->mips.resize(1);black->mips[0].SetSizes(64,64);
  for(int y=0;y<64;++y)for(int x=0;x<64;++x)black->mips[0][y][x]=NGfx::SPixel8888(0,0,0,255);
  CObj<FixtureSWTexture> background=new FixtureSWTexture(black);
  spots->CreateSpot(background,0,CVec2(0,0),CVec2(256,256),0);
  spots->CreateSpot(o,a,CVec2(0,0),CVec2(256,256),0);
  CObj<NGfx::CTexture> target=NGfx::MakeTexture(256,256,1,
    NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  { NGfx::CTextureLock<NGfx::SPixel8888> p(target,0,NGfx::INPLACE);
    for(int y=0;y<256;++y)for(int x=0;x<256;++x)p[y][x]=NGfx::SPixel8888(0,0,0,255); }
  spots->Draw(target,CTPoint<int>(256,256));
  { NGfx::CTextureLock<NGfx::SPixel8888> p(target,0,NGfx::INPLACE);
    if(p[64][64].r<215 || p[64][192].r!=0)return 178; }
  // The bump path must use the same normalized mask coordinates.
  CObj<CSWTextureData> flat=new CSWTextureData;
  flat->mips.resize(1);flat->mips[0].SetSizes(64,64);
  for(int y=0;y<64;++y)for(int x=0;x<64;++x)flat->mips[0][y][x]=NGfx::SPixel8888(128,128,255,255);
  CObj<FixtureSWTexture> neutral=new FixtureSWTexture(flat);
  CObj<CSWTextureData> slope=new CSWTextureData;
  slope->mips.resize(1);slope->mips[0].SetSizes(64,64);
  for(int y=0;y<64;++y)for(int x=0;x<64;++x)slope->mips[0][y][x]=NGfx::SPixel8888(192,128,255,255);
  CObj<FixtureSWTexture> tilted=new FixtureSWTexture(slope);
  CPtr<ISW2DScene> bumps=Make2DSWScene();
  bumps->CreateSpot(neutral,0,CVec2(0,0),CVec2(256,256),0);
  bumps->CreateSpot(tilted,a,CVec2(0,0),CVec2(256,256),0);
  bumps->DrawBump(target,CTPoint<int>(256,256),1);
  { NGfx::CTextureLock<NGfx::SPixel8888> p(target,0,NGfx::INPLACE);
    if(p[64][64].r<=160 || abs(int(p[64][192].r)-128)>1 || abs(int(p[64][192].g)-128)>1) {
      fprintf(stderr,"spot bump normals left=%u,%u,%u right=%u,%u,%u\n",p[64][64].r,p[64][64].g,p[64][64].b,p[64][192].r,p[64][192].g,p[64][192].b);return 179;
    } }
  CObj<NGfx::CTexture> grass=NGfx::MakeTexture(1024,1024,4,NGfx::SPixel8888::ID,NGfx::TRANSPARENT_TEXTURE,NGfx::CLAMP);
  CObj<NGfx::CTexture> effect=NGfx::MakeTexture(256,256,4,NGfx::SPixel8888::ID,NGfx::TRANSPARENT_TEXTURE,NGfx::CLAMP);
  if(!IsValid(grass) || !IsValid(effect))return 180;
  NGScene::CloseAllResources();NGScene::StopResourceLoadingThread();NGScene::ClearResourceDirs();
  printf("HD terrain: five native assets, both texture keys, mip chains, rotations, mixed densities, color/bump masks, transparent cache coexistence and full coverage passed\n");
  return 0;
}
CObj<NGfx::CGeometry> Quad(float left,float top,float right,float bottom,float z);
void Draw(NGfx::CRenderContext& context,NGfx::CGeometry* geometry);
int RunGraphicsOptions() {
  if(NGlobal::GetVar("gfx_hd_textures",0).GetInt()!=1 || !NGScene::HDTexturesEnabled())return 181;
  // Existing profiles must not retain the removed low-quality presets.
  NGlobal::SetVar("gfx_resolution",wstring(L"1024x768"));
  NGlobal::SetVar("gfx_fullscreen",0);
  NGlobal::SetVar("gfx_texture_mip",3);
  NGlobal::SetVar("gfx_texture_usedxt",1);
  NGlobal::SetVar("gfx_terrain_565",1);
  NGlobal::SetVar("gfx_shadows",0);
  NGlobal::SetVar("gfx_vsync",0);
  if(!NGScene::SetModeFromConfig(false))return 50;
  for(const char* name:{"gfx_texture_mip","gfx_texture_usedxt","gfx_terrain_565","gfx_16bit_textures","gfx_fastest"})
    if(NGlobal::GetVar(name,-1).GetInt()!=0)return 51;
  if(NGlobal::GetVar("gfx_shadows",0).GetInt()!=1 ||
     NGlobal::GetVar("gfx_depth_tex_resolution",0).GetInt()!=2048 ||
     NGlobal::GetVar("gfx_cl_cube_resolution",0).GetInt()!=256)return 52;
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 53;
  const unsigned hdRevision=NGScene::GetTextureResourceRevision();
  NGlobal::SetVar("gfx_hd_textures",0);
  { CDynamicCast<NGfx::I2DBuffer> cache(NGfx::GetTransparentTextureCache());
    if(NGScene::HDTexturesEnabled() || NGScene::GetTextureResourceRevision()!=hdRevision+1 ||
       !cache || cache->GetXSize()!=1024)return 182; }
  NGlobal::SetVar("gfx_hd_textures",1);
  { CDynamicCast<NGfx::I2DBuffer> cache(NGfx::GetTransparentTextureCache());
    if(!NGScene::HDTexturesEnabled() || NGScene::GetTextureResourceRevision()!=hdRevision+2 ||
       !cache || cache->GetXSize()!=4096)return 183; }
  NGlobal::SetVar("gfx_anisotropic_filter",1);
  NGfx::Flip();
  if(NGfx::pDevice->PresentationResetFlags()&(BGFX_RESET_VSYNC|BGFX_RESET_MAXANISOTROPY))return 54;
  NGlobal::SetVar("gfx_vsync",1);NGlobal::SetVar("gfx_anisotropic_filter",16);
  NGfx::Flip();
  if((NGfx::pDevice->PresentationResetFlags()&(BGFX_RESET_VSYNC|BGFX_RESET_MAXANISOTROPY))!=
     (BGFX_RESET_VSYNC|BGFX_RESET_MAXANISOTROPY))return 55;
  NGlobal::SetVar("gfx_vsync",0);NGlobal::SetVar("gfx_anisotropic_filter",1);
  NGfx::Flip();
  if(NGfx::pDevice->PresentationResetFlags()&(BGFX_RESET_VSYNC|BGFX_RESET_MAXANISOTROPY))return 56;
  if(!NGfx::pDevice->Healthy())return 57;
  // GPU image test: filtering a stair-step edge must create intermediate
  // coverage while preserving both uniform regions and opaque alpha.
  CObj<NGfx::CTexture> pattern=NGfx::MakeTexture(128,128,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(pattern,0,NGfx::INPLACE);
    for(int y=0;y<128;++y)for(int x=0;x<128;++x)
      lock[y][x]=x>y/2+32?NGfx::SPixel8888(255,255,255,255):NGfx::SPixel8888(0,0,0,255);}
  auto geometry=Quad(-1-1.0f/128,1+1.0f/128,1-1.0f/128,-1+1.0f/128,0.5f);
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);context.SetTexture(0,pattern);
  context.ClearBuffers(0xff000000);Draw(context,geometry);
  CArray2D<NGfx::SPixel8888> original,filtered;
  NGlobal::SetVar("gfx_antialiasing",0);NGfx::MakeScreenShot(&original,false);
  NGlobal::SetVar("gfx_antialiasing",1);NGfx::ApplySceneAntialiasing();NGfx::MakeScreenShot(&filtered,false);
  int smooth=0;
  for(int y=8;y<120;++y)for(int x=8;x<120;++x) {
    if(original[y][x].r!=0 && original[y][x].r!=255)return 58;
    if(filtered[y][x].r>0 && filtered[y][x].r<255)++smooth;
    if(filtered[y][x].a!=255)return 59;
  }
  if(smooth<50 || filtered[64][16].r!=0 || filtered[64][112].r!=255)return 60;
  // Fine UI strokes are composed after FXAA. Require exact texels, including
  // after presentation and with AA toggled: neither path may filter the UI.
  CObj<NGfx::CTexture> ui=NGfx::MakeTexture(32,32,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(ui,0,NGfx::INPLACE);
    for(int y=0;y<32;++y)for(int x=0;x<32;++x)
      lock[y][x]=(x+y)%2?NGfx::SPixel8888(255,255,255,255):NGfx::SPixel8888(0,0,0,255);}
  context.ClearBuffers(0xff000000);Draw(context,geometry);
  NGfx::ApplySceneAntialiasing();
  context.SetTexture(0,ui,true);
  auto uiGeometry=Quad(0.5f-1.0f/128,1+1.0f/128,1-1.0f/128,0.5f+1.0f/128,0.5f);
  Draw(context,uiGeometry);
  CArray2D<NGfx::SPixel8888> composed;
  NGfx::MakeScreenShot(&composed,false);
  for(int y=0;y<128;++y)for(int x=0;x<128;++x) {
    if(x>=96 && y<32) {
      const int value=((x-96+y)%2)?255:0;
      if(composed[y][x].r!=value || composed[y][x].g!=value || composed[y][x].b!=value || composed[y][x].a!=255)return 62;
    } else if(composed[y][x].color!=filtered[y][x].color)return 63;
  }
  NGfx::Flip();NGfx::MakeScreenShot(&filtered,false);
  for(int y=0;y<128;++y)for(int x=0;x<128;++x)
    if(filtered[y][x].color!=composed[y][x].color)return 64;
  NGlobal::SetVar("gfx_antialiasing",0);NGfx::MakeScreenShot(&filtered,false);
  for(int y=0;y<128;++y)for(int x=0;x<128;++x)
    if(filtered[y][x].color!=composed[y][x].color)return 65;
  // Legacy transient geometry expires when Flip advances its buffer frame.
  geometry=Quad(-1-1.0f/128,1+1.0f/128,1-1.0f/128,-1+1.0f/128,0.5f);
  context.SetTexture(0,pattern);context.ClearBuffers(0xff000000);Draw(context,geometry);
  NGfx::ApplySceneAntialiasing();NGfx::MakeScreenShot(&filtered,false);
  for(int y=0;y<128;++y)for(int x=0;x<128;++x)
    if(filtered[y][x].color!=original[y][x].color)return 61;
  std::printf("Graphics: maximum quality restored; live v-sync/anisotropy on/off; scene FXAA edge pixels=%d; UI texels exact before/after presentation; exact AA-off restoration passed\n",smooth);
  return 0;
}
CObj<NGfx::CGeometry> Quad(float left,float top,float right,float bottom,float z) {
  CObj<NGfx::CGeometry> result;
  NGfx::CBufferLock<NGfx::SGeomVecFull> lock(&result,4);
  const CVec3 positions[]={CVec3(left,top,z),CVec3(right,top,z),CVec3(right,bottom,z),CVec3(left,bottom,z)};
  for(int i=0;i<4;++i) {
    lock[i]={};lock[i].pos=positions[i];
    NGfx::CalcTexCoords(&lock[i].tex,i==1 || i==2 ? 1.0f:0.0f,i>=2?1.0f:0.0f);
  }
  return result;
}
void Draw(NGfx::CRenderContext& context,NGfx::CGeometry* geometry) {
  STriangle triangles[]={STriangle(0,1,2),STriangle(0,2,3)};
  context.DrawPrimitive(geometry,NGfx::STriangleList(triangles,2,0));
}
bool Color(const CArray2D<NGfx::SPixel8888>& image,int x,int y,int r,int g,int b) {
  const auto& pixel=image[y][x];
  if(abs(int(pixel.r)-r)<=3 && abs(int(pixel.g)-g)<=3 && abs(int(pixel.b)-b)<=3)return true;
  fprintf(stderr,"Pixel %d,%d expected %d,%d,%d got %d,%d,%d\n",x,y,r,g,b,pixel.r,pixel.g,pixel.b);return false;
}
class LowRamCombinerProbe: public NGScene::CVBCombiner {
public:
  LowRamCombinerProbe(CFuncBase<std::vector<CPtr<NGScene::IPart>>>* parts,
                      NGScene::ELightmapType lighting,NGScene::ECombinerType usage):
    CVBCombiner(parts,lighting,usage,nullptr) {}
  void Prepare() { XFormPosition();Recalc(); }
  NGfx::CGeometry* Rebuild() { Recalc();return pValue; }
  NGfx::CGeometry* Geometry() const { return pValue; }
};
class FixedRenderColors {
  void* pages[2]={nullptr,nullptr};
  static void* Map(std::uintptr_t address) {
#if defined(_WIN32)
    return VirtualAlloc(reinterpret_cast<void*>(address),65536,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
#else
    // A hint, never MAP_FIXED: existing process mappings must remain intact.
    void* result=mmap(reinterpret_cast<void*>(address),65536,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if(result==MAP_FAILED)return nullptr;
    if(reinterpret_cast<std::uintptr_t>(result)!=address) {munmap(result,65536);return nullptr;}
    return result;
#endif
  }
  static void Unmap(void* page) {
    if(!page)return;
#if defined(_WIN32)
    VirtualFree(page,0,MEM_RELEASE);
#else
    munmap(page,65536);
#endif
  }
public:
  ~FixedRenderColors() {Unmap(pages[0]);Unmap(pages[1]);}
  bool Allocate(std::uint32_t first,std::uint32_t second,bool separateHigh=false) {
    if(sizeof(void*)!=8)return false;
    for(std::uintptr_t high=1;high<16;++high) {
      // Darwin may reject hints above its user VM range. A 4 GiB gap is
      // sufficient to keep distinct pointers with the same low 32 bits.
#if defined(__APPLE__)
      constexpr std::uintptr_t highGap=1;
#else
      constexpr std::uintptr_t highGap=32;
#endif
      pages[0]=Map((high<<32)|first);pages[1]=Map(((high+(separateHigh?highGap:0))<<32)|second);
      if(pages[0] && pages[1]) {
        new(pages[0]) CVec4(1,0,0,1);new(pages[1]) CVec4(0,1,0,1);return true;
      }
      Unmap(pages[0]);Unmap(pages[1]);pages[0]=pages[1]=nullptr;
    }
    return false;
  }
  const CVec4* Get(int index) const {return static_cast<const CVec4*>(pages[index]);}
};

struct RenderParameterQuad {
  CObj<NGScene::CObjectInfo> mesh;
  CObj<SelectionMeshNode> node;
  CObj<NGScene::IMaterial> material;
  CObj<NGScene::CNonePart> part;
  CObj<NGScene::CAutomaticCombiner> parts;
  CObj<LowRamCombinerProbe> vertices;
  CObj<NGScene::CIBCombiner> indices;
  NGScene::SRenderGeometryInfo geometry;
  void Initialize(float left,float right,const CVec3& color,float z=.5f) {
    using namespace NGScene;
    CObjectInfo::SData data;
    for(auto position:{CVec3(left,.5f,z),CVec3(right,.5f,z),CVec3(right,-.5f,z),CVec3(left,-.5f,z)}) {
      SVertex vertex{};vertex.pos=position;data.verts.push_back(vertex);
    }
    data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});
    mesh=new CObjectInfo;mesh->AssignFast(data);node=new SelectionMeshNode(mesh);
    material=CreateMaterial(color);part=new CNonePart(node,material,SFullGroupInfo());
    parts=new CAutomaticCombiner;parts->AddPart(part);
    vertices=new LowRamCombinerProbe(parts,LT_POSITION,CT_STATIC);vertices->Prepare();
    indices=new CIBCombiner(parts,LT_POSITION,IBTT_POSITIONS);
    geometry.pVertices=vertices.GetPtr();geometry.pTriLists[TLT_POSITION]=indices.GetPtr();geometry.pTriLists[TLT_GEOM]=indices.GetPtr();
  }
};


int RunOcclusionQueries() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 340;
  if(!NGfx::DoesSupportOcclusionQueries())return 341;
  NGfx::BgfxDevice unavailable;
  if(unavailable.SupportsOcclusionQueries() || unavailable.CreateOcclusionQuery() || unavailable.ReadOcclusionQuery({})!=1)return 342;
  CTransformStack identity;identity.Init();NGfx::CRenderContext context;
  context.SetScreenRT();context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);
  context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);
  context.SetColorWrite(NGfx::COLORWRITE_ALL);context.SetAlphaCombine(NGfx::COMBINE_NONE);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.ClearBuffers(0xff000000);
  context.SetVSConst(16,CVec4(1,0,0,1));Draw(context,Quad(-1,1,0,-1,.2f));context.Flush();
  CObj<NGfx::IOcclusionQuery> hidden=NGfx::CreateOcclusionQuery(),visible=NGfx::CreateOcclusionQuery(),mixed=NGfx::CreateOcclusionQuery(),empty=NGfx::CreateOcclusionQuery();
  if(!hidden || !visible || !mixed || !empty)return 343;
  context.SetDepth(NGfx::DEPTH_TESTONLY);context.SetColorWrite(NGfx::COLORWRITE_NONE);context.Use();
  hidden->Start();Draw(context,Quad(-1,1,0,-1,.8f));context.Flush();hidden->Finish();
  if(hidden->GetData()!=1)return 344; // No GPU frame submitted: unknown must stay visible.
  visible->Start();Draw(context,Quad(0,1,1,-1,.8f));context.Flush();visible->Finish();
  mixed->Start();Draw(context,Quad(-1,1,0,-1,.8f));context.Flush();
  context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,Quad(0,1,1,-1,.8f));context.Flush();mixed->Finish();
  empty->Start();empty->Finish();mixed->Flush();
  const int h=hidden->GetData(),v=visible->GetData(),m=mixed->GetData(),z=empty->GetData();
  std::printf("NATIVE-QUERY hidden=%d visible=%d mixed-two-submits=%d empty=%d unknown-before-frame=1\n",h,v,m,z);std::fflush(stdout);
  if(h!=0 || v!=1 || m!=1 || z!=1)return 345;
  hidden->Start();hidden->Finish();if(hidden->GetData()!=1)return 346;
  // Keep a finished invisible query across real drawable/device recreation.
  hidden->Start();Draw(context,Quad(-1,1,0,-1,.8f));context.Flush();hidden->Finish();hidden->Flush();
  if(hidden->GetData()!=0)return 347;
  if(!NGfx::SetMode(NGfx::SVideoMode(160,128,32,NGfx::WINDOWED),targets))return 348;
  if(hidden->GetData()!=1)return 349;
  hidden->Start();hidden->Finish();if(hidden->GetData()!=1)return 350;
  std::puts("NATIVE-QUERY conservative unsupported/empty/reset and real device recreation passed");return 0;
}
int RunOcclusionScene() {
  using namespace NGScene;
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 351;
  RenderParameterQuad quads[2];quads[0].Initialize(-.5f,.5f,CVec3(1,0,0),.2f);quads[1].Initialize(-.5f,.5f,CVec3(0,1,0),.8f);
  CSceneFragments scene;CPartFlags parts;parts.Clear();parts.Set(0);
  for(int i=1;i>=0;--i){SBound bound;quads[i].mesh->CalcBound(&bound);int index=scene.AddGeometry(nullptr,&quads[i].geometry,bound);scene.AddElement(index,parts,quads[i].material,nullptr,nullptr);}
  CTransformStack identity;identity.MakeProjective(CVec2(128,128),90,.01f,100);SHMatrix camera;MakeMatrix(&camera,VNULL3,CVec3(0,0,1));identity.SetCamera(camera);NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetScreenRT();context.ClearBuffers(0xff000000);
  const CVec4 color(1,1,1,1);CRenderCmdList commands;
  for(int f=1;f<int(scene.GetFragments().size());++f)commands.ops.push_back(CRenderCmdList::SOperation(scene.GetFragments()[f],RO_SOLID_COLOR,10,DPM_NORMAL,0,&color));
  vector<CPartFlags> occluded;Execute(nullptr,&context,identity,commands,scene,SLightInfo(),EM_DEPTH_SORT,&occluded);
  if(occluded.size()!=2 || !occluded[0].IsSet(0) || occluded[1].IsSet(0))return 352;
  scene.HideGeometry(occluded);
  if(scene.GetGeometryFlags(0)!=FST_SPLIT || scene.GetGeometryParts(0).IsSet(0) || !scene.GetGeometryParts(1).IsSet(0))return 353;
  // Preserve an earlier selection: hiding another part cannot re-enable part0.
  vector<CPartFlags> again(2);again[0].Clear();again[1].Clear();again[0].Set(1);scene.HideGeometry(again);
  if(scene.GetGeometryParts(0).IsSet(0) || scene.GetGeometryParts(0).IsSet(1))return 354;
  CRenderCmdList noCommands;Execute(nullptr,&context,identity,noCommands,scene,SLightInfo(),EM_NORMAL,&occluded);
  if(occluded.size()!=2 || !occluded[0].IsEmpty() || !occluded[1].IsEmpty())return 355;
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);if(!Color(image,64,64,255,255,255))return 356;
  std::puts("NATIVE-SCENE-QUERY actual Execute front-to-back/hidden flags/selection intersection/empty-list clearing passed");return 0;
}
int RunAlphaAdd() {
  NGfx::SRenderTargetsInfo targets;if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 357;
  CTransformStack identity;identity.Init();NGfx::CRenderContext context;
  context.SetScreenRT();context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);context.SetStencil(NGfx::STENCIL_NONE);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  for(float alpha:{0.f,.5f,1.f}) {
    context.SetAlphaCombine(NGfx::COMBINE_NONE);context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(.2f,.1f,.1f,1));Draw(context,Quad(-1,1,1,-1,.5f));
    context.SetAlphaCombine(NGfx::COMBINE_ADD_SRC_ALPHA_MUL);context.SetVSConst(16,CVec4(.4f,.6f,.2f,alpha));Draw(context,Quad(-1,1,1,-1,.5f));
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
    if(!Color(image,64,64,int((.2f+.4f*alpha)*255+.5f),int((.1f+.6f*alpha)*255+.5f),int((.1f+.2f*alpha)*255+.5f)))return 358;
  }
  std::puts("NATIVE-ALPHA-ADD actual SRC_ALPHA plus ONE RGB controls 0/half/full passed");return 0;
}
int RunRenderParameterOrder() {
  using namespace NGScene;
  FixedRenderColors colors;
  if(!colors.Allocate(0x3f800000u,0x7fc00000u)) {std::fprintf(stderr,"cannot reserve two real color-constant pages\n");return 230;}
  std::printf("native render color pointers: red=%p green=%p (green low word is a quiet-NaN float)\n",
    static_cast<const void*>(colors.Get(0)),static_cast<const void*>(colors.Get(1)));
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 231;
  RenderParameterQuad quads[2];quads[0].Initialize(-.5f,.5f,CVec3(1,0,0));quads[1].Initialize(-.5f,.5f,CVec3(0,1,0));
  CSceneFragments scene;CPartFlags parts;parts.Clear();parts.Set(0);
  for(int i=0;i<2;++i) {
    SBound bound;quads[i].mesh->CalcBound(&bound);
    const int index=scene.AddGeometry(nullptr,&quads[i].geometry,bound);
    scene.AddElement(index,parts,quads[i].material,nullptr,nullptr);
  }
  if(scene.GetFragments().size()!=3)return 232;
  CTransformStack identity;identity.Init();NGfx::CRenderContext context;
  context.SetCulling(NGfx::CULL_NONE);context.SetScreenRT();
  auto operation=[&](int color) {return CRenderCmdList::SOperation(scene.GetFragments()[color+1],
    RO_SOLID_COLOR,10,DPM_NONE,0,colors.Get(color));};
  auto capture=[&](const CRenderCmdList& commands,CArray2D<NGfx::SPixel8888>* image) {
    context.SetScreenRT();context.ClearBuffers(0xff000000);
    Execute(nullptr,&context,identity,commands,scene,SLightInfo());NGfx::MakeScreenShot(image,false);
  };
  CArray2D<NGfx::SPixel8888> image;
  for(int color=0;color<2;++color) {
    CRenderCmdList control;control.ops.push_back(operation(color));capture(control,&image);
    if(!Color(image,64,64,color==0?255:0,color==1?255:0,0))return 233;
  }
  for(bool reversed:{false,true}) {
    CRenderCmdList commands;commands.ops={operation(reversed?1:0),operation(reversed?0:1)};capture(commands,&image);
    const auto& pixel=image[64][64];std::printf("native sorted render: reversed=%d center=%u,%u,%u expected=0,255,0\n",
      int(reversed),unsigned(pixel.r),unsigned(pixel.g),unsigned(pixel.b));std::fflush(stdout);
    if(!Color(image,64,64,0,255,0)) {
      std::fprintf(stderr,"valid color pointers with a NaN-shaped low word changed native draw order\n");return 234;
    }
  }
  CRenderCmdList passes;auto laterRed=operation(0);laterRed.nPass=20;
  passes.ops={laterRed,operation(1)};capture(passes,&image);
  if(!Color(image,64,64,255,0,0))return 236;
  {
    alignas(CRenderCmdList::UParameter) unsigned char storage[sizeof(CRenderCmdList::UParameter)];
    std::memset(storage,0xcc,sizeof(storage));auto* parameter=new(storage) CRenderCmdList::UParameter;
    std::uintptr_t actual=1;std::memcpy(&actual,parameter,sizeof(actual));if(actual!=0)return 237;
  }
  // Whole-width sorting must not inherit stack bytes above a float payload.
  for(float value:{0.f,-0.f,0.5f}) {
    alignas(CRenderCmdList::UParameter) unsigned char storage[sizeof(CRenderCmdList::UParameter)];
    std::memset(storage,0xcc,sizeof(storage));
    auto* parameter=new(storage) CRenderCmdList::UParameter(value);
    std::uintptr_t actual=0;std::memcpy(&actual,parameter,sizeof(actual));
    std::uint32_t expected=0;std::memcpy(&expected,&value,sizeof(expected));
    if(actual!=expected || parameter->f!=value)return 235;
  }
  return 0;
}

int RunRenderParameterAlias() {
  using namespace NGScene;
  FixedRenderColors colors;
  if(!colors.Allocate(0x10000000u,0x10000000u,true))return 240;
  std::printf("native x64 distinct constants: left=%p right=%p sameLowWord=1\n",
    static_cast<const void*>(colors.Get(0)),static_cast<const void*>(colors.Get(1)));
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 241;
  RenderParameterQuad quads[2];quads[0].Initialize(-.75f,-.1f,CVec3(1,0,0));quads[1].Initialize(.1f,.75f,CVec3(0,1,0));
  CSceneFragments scene;CPartFlags parts;parts.Clear();parts.Set(0);
  for(int i=0;i<2;++i) {
    SBound bound;quads[i].mesh->CalcBound(&bound);
    const int index=scene.AddGeometry(nullptr,&quads[i].geometry,bound);
    scene.AddElement(index,parts,quads[i].material,nullptr,nullptr);
  }
  if(scene.GetFragments().size()!=3)return 242;
  CTransformStack identity;identity.Init();NGfx::CRenderContext context;
  context.SetCulling(NGfx::CULL_NONE);context.SetScreenRT();
  auto operation=[&](int color) {return CRenderCmdList::SOperation(scene.GetFragments()[color+1],
    RO_SOLID_COLOR,10,DPM_NONE,0,colors.Get(color));};
  auto capture=[&](const CRenderCmdList& commands,CArray2D<NGfx::SPixel8888>* image) {
    context.SetScreenRT();context.ClearBuffers(0xff000000);
    Execute(nullptr,&context,identity,commands,scene,SLightInfo());NGfx::MakeScreenShot(image,false);
  };
  CArray2D<NGfx::SPixel8888> image;
  for(int color=0;color<2;++color) {
    CRenderCmdList control;control.ops.push_back(operation(color));capture(control,&image);
    if(!Color(image,color==0?32:96,64,color==0?255:0,color==1?255:0,0))return 243;
  }
  for(bool reversed:{false,true}) {
    CRenderCmdList commands;commands.ops={operation(reversed?1:0),operation(reversed?0:1)};capture(commands,&image);
    const auto& left=image[64][32];const auto& right=image[64][96];
    std::printf("native x64 batching: reversed=%d left=%u,%u,%u right=%u,%u,%u expected=red/green\n",
      int(reversed),unsigned(left.r),unsigned(left.g),unsigned(left.b),unsigned(right.r),unsigned(right.g),unsigned(right.b));std::fflush(stdout);
    if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0)) {
      std::fprintf(stderr,"native batch merged distinct x64 color pointers sharing their low word\n");return 244;
    }
  }
  return 0;
}

class AmbientTextureNode: public CPtrFuncBase<NGfx::CTexture> {
  void Recalc() override {}
public:
  explicit AmbientTextureNode(NGfx::CTexture* texture) {pValue=texture;}
};
class AmbientColorNode: public CFuncBase<CVec3> {
  void Recalc() override {}
public:
  AmbientColorNode(): CFuncBase<CVec3>(CVec3(1,1,1)) {}
};
class AmbientVersionNode: public CVersioningBase {void Recalc() override {}};
struct AmbientDiffuseObserved {};
class AmbientPassObserver: public NGScene::ICacheLightRender {
  OBJECT_BASIC_METHODS(AmbientPassObserver);
public:
  bool observed=false;
  int GetLightingOptions() override {return 1;}
  void RenderCL(NGfx::CRenderContext* context,NGScene::IRender*,CTransformStack*,NGScene::CSceneFragments*,bool,const CVec4&,bool,int) override {
    // The real ambient producer/executor has drawn its diffuse stage to register1.
    // Observe that completed stage, before unrelated light-cache multiplication.
    CTransformStack identity;identity.Init();context->SetScreenRT();context->ClearBuffers(0xff000000);
    context->SetTransform(identity.Get());context->SetCulling(NGfx::CULL_NONE);
    context->SetDepth(NGfx::DEPTH_NONE);context->SetStencil(NGfx::STENCIL_NONE);
    context->SetAlphaCombine(NGfx::COMBINE_NONE);context->SetVertexShader(vsTexture);context->SetPixelShader(psTextureCopyAlpha);
    context->SetTexture(0,NGfx::GetRegisterTexture(1),true);Draw(*context,Quad(-1,1,1,-1,.5f));
    observed=true;throw AmbientDiffuseObserved();
  }
};
int RunAmbientDecalTexture() {
  using namespace NGScene;
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=2;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 260;
  CObj<NGfx::CTexture> diffuse=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  CObj<NGfx::CTexture> lightmap=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(diffuse,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(255,0,0,255);}
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(lightmap,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(0,255,0,255);}
  CObj<AmbientTextureNode> textureNode=new AmbientTextureNode(diffuse);
  CObj<AmbientColorNode> color=new AmbientColorNode;CObj<AmbientVersionNode> version=new AmbientVersionNode;
  CObj<AmbientPassObserver> observer=new AmbientPassObserver;
  CObj<CDirectionalLight> light=new CDirectionalLight(color,color,VNULL3,CVec3(0,0,-1),VNULL3,CVec2(1,1),
    10,version,color,false,0,observer,color,color);
  CObjectInfo::SData data;
  for(auto position:{CVec3(-.5f,.5f,.5f),CVec3(.5f,.5f,.5f),CVec3(.5f,-.5f,.5f),CVec3(-.5f,-.5f,.5f)}) {
    SVertex vertex{};vertex.pos=position;vertex.tex=CVec2(.5f,.5f);data.verts.push_back(vertex);
  }
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});
  CObj<CObjectInfo> mesh=new CObjectInfo;mesh->AssignFast(data);CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  CObj<IMaterial> overlay=CreateMaterial(CVec3(1,1,1),textureNode,nullptr,0,VNULL3,nullptr,nullptr,nullptr,0,0,MA_OVERLAY|MA_2SIDED);
  for(int alpha:{255,128,0})for(int kind=0;kind<3;++kind) {
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(diffuse,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(alpha,0,0,alpha);}
    CObj<IMaterial> material;
    if(kind==0)material=CreateMaterial(CVec3(1,1,1),textureNode,nullptr,0,VNULL3,nullptr,nullptr,nullptr,0,0,MA_OPAQUE|MA_2SIDED);
    else if(kind==1)material=overlay.GetPtr();else material=overlay->GetExactDecal();
    CObj<CNonePart> part=new CNonePart(node,material,SFullGroupInfo());
    CObj<CAutomaticCombiner> parts=new CAutomaticCombiner;parts->AddPart(part);
    CObj<LowRamCombinerProbe> vertices=new LowRamCombinerProbe(parts,LT_NONE,CT_STATIC);vertices->Prepare();
    CObj<CIBCombiner> indices=new CIBCombiner(parts,LT_NONE,IBTT_VERTICES);
    SRenderGeometryInfo geometry;geometry.pVertices=vertices.GetPtr();geometry.pTriLists[TLT_GEOM]=indices.GetPtr();
    CSceneFragments scene;SBound bound;mesh->CalcBound(&bound);CPartFlags flags;flags.Clear();flags.Set(0);
    const int index=scene.AddGeometry(nullptr,&geometry,bound);scene.AddElement(index,flags,material,lightmap,nullptr);
    CTransformStack identity;identity.Init();NGfx::CRenderContext context;
    context.SetVirtualRT();context.SetRegister(1);context.ClearBuffers(0xff000000);context.SetTransform(identity.Get());
    context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);
    context.SetAlphaCombine(NGfx::COMBINE_NONE);context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
    context.SetVSConst(16,CVec4(0,0,0,1));Draw(context,Quad(-1,1,1,-1,.5f));
    context.SetPSConst(0,CVec4(1,1,1,1));
    observer->observed=false;
    try {light->Render(&identity,&identity,&context,RP_SHOWLIGHTMAPPED,nullptr,scene,SParticleLMRenderTargetInfo());}
    catch(const AmbientDiffuseObserved&) {}
    if(!observer->observed)return 261;
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
    const auto& pixel=image[64][64];std::printf("native ambient diffuse: kind=%d alpha=%d pixel=%u,%u,%u expected=%d,0,0\n",kind,alpha,pixel.r,pixel.g,pixel.b,alpha);std::fflush(stdout);
    if(!Color(image,64,64,alpha,0,0))return 262;
  }
  return 0;
}

class SurfaceLightingOptions: public NGScene::ICacheLightRender {
  OBJECT_BASIC_METHODS(SurfaceLightingOptions);
public:
  bool unexpectedCacheCall=false;
  int GetLightingOptions() override {return 3;}
  void RenderCL(NGfx::CRenderContext*,NGScene::IRender*,CTransformStack*,NGScene::CSceneFragments*,bool,const CVec4&,bool,int) override {unexpectedCacheCall=true;}
};
int RunLitSurfaceAlpha() {
  using namespace NGScene;
  NGlobal::SetVar("gfx_blur_sun",0);
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=5;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 270;
  CObj<NGfx::CTexture> diffuse=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  CObj<NGfx::CTexture> bump=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  CObj<NGfx::CTexture> lightmap=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(bump,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(128,128,255,255);}
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(lightmap,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(0,0,0,255);}
  CObj<AmbientTextureNode> textureNode=new AmbientTextureNode(diffuse),bumpNode=new AmbientTextureNode(bump);
  CObj<AmbientColorNode> color=new AmbientColorNode;CObj<AmbientVersionNode> version=new AmbientVersionNode;
  CObj<SurfaceLightingOptions> options=new SurfaceLightingOptions;
  CObj<CDirectionalLight> light=new CDirectionalLight(color,color,VNULL3,CVec3(0,0,-1),VNULL3,CVec2(1,1),
    10,version,color,false,0,options,color,color);
  CObjectInfo::SData data;
  for(auto position:{CVec3(-.5f,.5f,.5f),CVec3(.5f,.5f,.5f),CVec3(.5f,-.5f,.5f),CVec3(-.5f,-.5f,.5f)}) {
    SVertex vertex{};vertex.pos=position;vertex.tex=CVec2(.5f,.5f);
    NGfx::CalcCompactVector(&vertex.normal,CVec3(0,0,1));NGfx::CalcCompactVector(&vertex.texU,CVec3(1,0,0));
    NGfx::CalcCompactVector(&vertex.texV,CVec3(0,1,0));data.verts.push_back(vertex);
  }
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});
  CObj<CObjectInfo> mesh=new CObjectInfo;mesh->AssignFast(data);CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  SDynamicAmbientInfo dynamic;dynamic.Clear();for(int i=0;i<6;++i)dynamic.GetVec4()[i]=CVec4(.25f,.25f,.25f,0);
  for(int family=0;family<4;++family)for(int alpha:{128,0,255})for(int kind=0;kind<3;++kind) {
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(diffuse,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(alpha/4,0,0,alpha);}
    CObj<IMaterial> base=CreateMaterial(CVec3(1,1,1),textureNode,(family&1)?bumpNode.GetPtr():nullptr,0,VNULL3,
      nullptr,nullptr,nullptr,0,0,(kind==0?MA_OPAQUE:MA_OVERLAY)|MA_2SIDED);
    CObj<IMaterial> material=kind==2?base->GetExactDecal():base.GetPtr();
    CObj<CNonePart> part=new CNonePart(node,material,SFullGroupInfo());
    CObj<CAutomaticCombiner> parts=new CAutomaticCombiner;parts->AddPart(part);
    CObj<LowRamCombinerProbe> vertices=new LowRamCombinerProbe(parts,LT_NONE,CT_STATIC);vertices->Prepare();
    CObj<CIBCombiner> indices=new CIBCombiner(parts,LT_NONE,IBTT_VERTICES);
    SRenderGeometryInfo geometry;geometry.pVertices=vertices.GetPtr();geometry.pTriLists[TLT_GEOM]=indices.GetPtr();geometry.pTriLists[TLT_POSITION]=indices.GetPtr();
    CSceneFragments scene;SBound bound;mesh->CalcBound(&bound);CPartFlags flags;flags.Clear();flags.Set(0);
    const int index=scene.AddGeometry(nullptr,&geometry,bound);
    scene.AddElement(index,flags,material,family<2?lightmap.GetPtr():nullptr,family>=2?&dynamic:nullptr);
    CTransformStack identity;identity.Init();NGfx::CRenderContext context;context.SetVirtualRT();
    for(int reg=0;reg<5;++reg) {context.SetRegister(reg);context.ClearBuffers(0);}
    context.SetRegister(0);context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);
    context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);context.SetAlphaCombine(NGfx::COMBINE_NONE);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.SetVSConst(16,CVec4(0,0,1,0));
    Draw(context,Quad(-1,1,1,-1,.5f));context.SetPSConst(4,CVec4(7,7,7,.25f));
    light->Render(&identity,&identity,&context,RP_GF3_CL,nullptr,scene,SParticleLMRenderTargetInfo());
    if(options->unexpectedCacheCall)return 271;
    context.SetScreenRT();context.ClearBuffers(0);context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);
    context.SetDepth(NGfx::DEPTH_NONE);context.SetStencil(NGfx::STENCIL_NONE);context.SetAlphaCombine(NGfx::COMBINE_NONE);
    context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);context.SetTexture(0,NGfx::GetRegisterTexture(0),true);
    Draw(context,Quad(-1,1,1,-1,.5f));CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
    const auto& pixel=image[64][64];const int expectedAlpha=kind==0?255:alpha;
    std::printf("native lit surface: family=%d kind=%d diffuseAlpha=%d pixel=%u,%u,%u,%u expectedAlpha=%d blue=%d\n",
      family,kind,alpha,pixel.r,pixel.g,pixel.b,pixel.a,expectedAlpha,255-expectedAlpha);std::fflush(stdout);
    if(abs(int(pixel.a)-expectedAlpha)>3 || abs(int(pixel.b)-(255-expectedAlpha))>3)return 272;
  }
  return 0;
}

// Reach the native cached-light producer without changing production visibility.
struct CachedPointAccess {friend auto CachedPointMethod(CachedPointAccess);};
template<auto method> struct CachedPointFriend {
  friend auto CachedPointMethod(CachedPointAccess) {return method;}
};
template struct CachedPointFriend<&NGScene::CLightmapTracker::RenderPointNoShadows>;
template<class Signature> struct CachedPointTarget;
template<class Owner,class Target,class... Rest> struct CachedPointTarget<void (Owner::*)(Target*,Rest...)> {using Type=Target;};
using NativeCachedPointTarget=CachedPointTarget<decltype(CachedPointMethod(CachedPointAccess{}))>::Type;
struct CachedPointShadowAccess {friend auto CachedPointShadowMethod(CachedPointShadowAccess);};
template<auto method> struct CachedPointShadowFriend {
  friend auto CachedPointShadowMethod(CachedPointShadowAccess) {return method;}
};
template struct CachedPointShadowFriend<&NGScene::CLightmapTracker::RenderPointLightShadowed>;
int RunCachedPointLighting(bool bumped = false,bool fastShadow = false,int packedChannel = -1) {
  using namespace NGScene;
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 280;
  CObjectInfo::SData data;
  for(auto position:{CVec3(-.75f,.75f,.5f),CVec3(.75f,.75f,.5f),CVec3(.75f,-.75f,.5f),CVec3(-.75f,-.75f,.5f)}) {
    SVertex vertex{};vertex.pos=position;vertex.tex=CVec2(.5f,.5f);
    NGfx::CalcCompactVector(&vertex.normal,CVec3(0,0,1));NGfx::CalcCompactVector(&vertex.texU,CVec3(1,0,0));
    NGfx::CalcCompactVector(&vertex.texV,CVec3(0,1,0));data.verts.push_back(vertex);
  }
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});
  CObj<CObjectInfo> mesh=new CObjectInfo;mesh->AssignFast(data);CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  CObj<NGfx::CTexture> bumpTexture,diffuseTexture;
  CObj<AmbientTextureNode> bumpNode,diffuseNode;
  CObj<NGfx::CCubeTexture> depth[2];
  if(bumped) {
    bumpTexture=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(bumpTexture,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(128,128,255,255);}
    bumpNode=new AmbientTextureNode(bumpTexture);
    diffuseTexture=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(diffuseTexture,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(255,255,255,255);}
    diffuseNode=new AmbientTextureNode(diffuseTexture);
  }
  if(bumped || fastShadow) {
    for(int occluded=0;occluded<2;++occluded) {
      depth[occluded]=NGfx::MakeCubeTexture(4,1,NGfx::SPixel8888::ID,NGfx::REGULAR);
      for(int face=0;face<6;++face) {
        NGfx::CTextureLock<NGfx::SPixel8888> lock(depth[occluded],static_cast<NGfx::EFace>(face),0,NGfx::INPLACE);
        const int value=occluded?0:255;
        for(int y=0;y<4;++y)for(int x=0;x<4;++x){NGfx::SPixel8888 pixel(value,value,value,value);if(packedChannel>=0){pixel=NGfx::SPixel8888(255-value,255-value,255-value,255-value);switch(packedChannel){case 0:pixel.a=value;break;case 1:pixel.r=value;break;case 2:pixel.g=value;break;case 3:pixel.b=value;break;}}lock[y][x]=pixel;}
      }
    }
  }
  CObj<IMaterial> material=CreateMaterial(CVec3(1,1,1),diffuseNode.GetPtr(),bumpNode.GetPtr());
  if(bumped && material->GetMaterialInfo().pBump!=bumpTexture.GetPtr())return 284;
  CObj<CNonePart> part=new CNonePart(node,material,SFullGroupInfo());
  CObj<CAutomaticCombiner> parts=new CAutomaticCombiner;parts->AddPart(part);
  CObj<LowRamCombinerProbe> vertices=new LowRamCombinerProbe(parts,LT_NONE,CT_STATIC);vertices->Prepare();
  CObj<CIBCombiner> indices=new CIBCombiner(parts,LT_NONE,IBTT_VERTICES);
  SRenderGeometryInfo geometry;geometry.pVertices=vertices.GetPtr();geometry.pTriLists[TLT_GEOM]=indices.GetPtr();
  CSceneFragments scene;SBound bound;mesh->CalcBound(&bound);CPartFlags flags;flags.Clear();flags.Set(0);
  const int index=scene.AddGeometry(nullptr,&geometry,bound);scene.AddElement(index,flags,material,nullptr,nullptr);
  CObj<CLightmapTracker> tracker=new CLightmapTracker;
  CTransformStack identity;identity.Init();NGfx::CRenderContext context;
  auto capture=[&](const CVec3& center,float radius,const CVec3& color,bool occluded=false,bool twoPassControl=false) {
    context.SetScreenRT();context.ClearBuffers(0xff000000);context.SetTransform(identity.Get());
    context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);
    context.SetColorWrite(NGfx::COLORWRITE_ALL);context.SetAlphaCombine(NGfx::COMBINE_NONE);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.SetVSConst(16,CVec4(0,0,0,1));
    Draw(context,Quad(-1,1,1,-1,.5f));
    NativeCachedPointTarget target(&scene,&context,&identity,0);
    if(bumped || fastShadow) (tracker.GetPtr()->*CachedPointShadowMethod(CachedPointShadowAccess{}))(&target,center,radius,color,depth[occluded?1:0].GetPtr(),0,fastShadow && !twoPassControl,packedChannel<0?0:packedChannel);
    else (tracker.GetPtr()->*CachedPointMethod(CachedPointAccess{}))(&target,center,radius,color);
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);return image;
  };
  for(int control=0;control<3;++control) {
    const auto image=capture(control==2?CVec3(0,0,10):CVec3(0,0,1.5f),control==1?.01f:control==2?1.f:6.f,
      control==0?CVec3(0,0,0):CVec3(1,1,1));
    if(!Color(image,64,64,0,0,0))return 281;
  }
  if(bumped || fastShadow) {
    CObj<IMaterial> plain=CreateMaterial(CVec3(1,1,1));
    scene.GetFragments()[1]->pMaterial=plain.GetPtr();
    const auto visible=capture(CVec3(0,0,1.5f),6,CVec3(1,1,1),false,true);
    const auto hidden=capture(CVec3(0,0,1.5f),6,CVec3(1,1,1),true,true);
    std::printf("native two-pass depth controls: visible=%u hidden=%u\n",visible[64][64].r,hidden[64][64].r);std::fflush(stdout);
    if(abs(int(visible[64][64].r)-82)>6 || !Color(hidden,64,64,0,0,0))return 285;
    scene.GetFragments()[1]->pMaterial=material.GetPtr();
  }
  for(int test=0;test<3;++test) {
    const float distance=test==0?1.f:2.f,radius=test==2?12.f:6.f;
    const auto image=capture(CVec3(0,0,.5f+distance),radius,CVec3(1,1,1));
    // Original vertex attenuation is interpolated; all four vertices have d*d+1.125.
    const int expected=int(255.f/(1+36*(distance*distance+1.125f)/(radius*radius))+.5f);
    const auto& pixel=image[64][64];std::printf("native cached point: bumped=%d fastShadow=%d distance=%.1f radius=%.1f rgb=%u,%u,%u expected=%d\n",
      int(bumped),int(fastShadow),distance,radius,pixel.r,pixel.g,pixel.b,expected);std::fflush(stdout);
    if(abs(int(pixel.r)-expected)>6 || abs(int(pixel.g)-expected)>6 || abs(int(pixel.b)-expected)>6)return 282;
  }
  const auto back=capture(CVec3(0,0,-.5f),6,CVec3(1,1,1));
  if(!Color(back,64,64,0,0,0))return 283;
  if(bumped) {
    const auto hidden=capture(CVec3(0,0,1.5f),6,CVec3(1,1,1),true);
    if(!Color(hidden,64,64,0,0,0))return 287;
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(bumpTexture,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(255,128,128,255);}
    const auto sideways=capture(CVec3(0,0,1.5f),6,CVec3(1,1,1));
    if(!Color(sideways,64,64,0,0,0))return 286;
  }
  if(fastShadow) {
    const auto hidden=capture(CVec3(0,0,1.5f),6,CVec3(1,1,1),true);
    if(!Color(hidden,64,64,0,0,0))return 288;
  }
  return 0;
}

int RunPackedPointChannels() {for(int channel=0;channel<4;++channel){std::printf("PACKED-NATIVE-CHANNEL %d\n",channel);int result=RunCachedPointLighting(false,true,channel);if(result)return result;}return 0;}

int RunResourceCleanup() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 290;
  CObj<NGfx::CTexture> live=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  if(!IsValid(live) || !live->HasMissionOwners())return 291;
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(live,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(73,147,221,255);}
  // Advance the real cache clock to a cleanup boundary, without changing MRU state by hand.
  while((NGfx::nCurrentFrame & 0x7f)!=0x35)NGfx::NextFrameBuffes();
  for(int cycle=0;cycle<2;++cycle) {
    CObj<NGfx::CTexture> retiring=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
    CObj<NGfx::CCubeTexture> retiringCube=NGfx::MakeCubeTexture(1,1,NGfx::SPixel8888::ID,NGfx::REGULAR);
    if(!IsValid(retiring) || !IsValid(retiringCube))return 292;
    CPtr<NGfx::CTexture> cleared=retiring.GetPtr();
    CPtr<CObjectBase> expired[]={retiring.GetBarePtr(),retiringCube.GetBarePtr()};
    retiring=nullptr;retiringCube=nullptr;
    // Resource contents clear immediately; only invalid ownership-list headers remain.
    if(IsValid(cleared) || cleared->pTB.GetPtr()!=nullptr)return 293;
    for(const auto& item:expired)if(IsValid(item) || !item->HasMissionOwners())return 294;
    for(int step=1;step<=128;++step) {
      NGfx::NextFrameBuffes((step & 1)!=0);
      const bool deferred=step<128;
      for(const auto& item:expired)if(item->HasMissionOwners()!=deferred) {
        std::fprintf(stderr,"native resource cleanup: cycle=%d step=%d frame=%d retained=%d expected=%d\n",
          cycle,step,NGfx::nCurrentFrame,int(item->HasMissionOwners()),int(deferred));return 295;
      }
      if(!IsValid(live) || !live->HasMissionOwners())return 296;
    }
    std::printf("native resource cleanup: cycle=%d kept invalid headers for127 steps, removed on128; live texture retained\n",cycle);
    std::fflush(stdout);
  }
  NGfx::CRenderContext context;CTransformStack identity;identity.Init();context.SetTransform(identity.Get());
  context.SetScreenRT();context.ClearBuffers(0xff000000);context.SetCulling(NGfx::CULL_NONE);
  context.SetDepth(NGfx::DEPTH_NONE);context.SetStencil(NGfx::STENCIL_NONE);context.SetColorWrite(NGfx::COLORWRITE_ALL);
  context.SetAlphaCombine(NGfx::COMBINE_NONE);context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);
  context.SetTexture(0,live);Draw(context,Quad(-1,1,1,-1,.5f));
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(!Color(image,64,64,73,147,221))return 297;
  return 0;
}

int RunCubeTextureFiltering() {
  NGlobal::SetVar("gfx_anisotropic_filter",1);
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 250;
  const NGfx::SPixel8888 colors[]={NGfx::SPixel8888(255,0,0,255),NGfx::SPixel8888(0,255,0,255),
    NGfx::SPixel8888(0,0,255,255),NGfx::SPixel8888(255,255,255,255),NGfx::SPixel8888(0,0,0,255),
    NGfx::SPixel8888(255,255,0,255),NGfx::SPixel8888(0,255,255,255)};
  CObj<NGfx::CTexture> ordinary=NGfx::MakeTexture(64,64,7,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  CObj<NGfx::CCubeTexture> cube=NGfx::MakeCubeTexture(64,7,NGfx::SPixel8888::ID,NGfx::REGULAR);
  for(int level=0;level<7;++level) {
    const int side=64>>level;
    {NGfx::CTextureLock<NGfx::SPixel8888> lock(ordinary,level,NGfx::INPLACE);
      for(int y=0;y<side;++y)for(int x=0;x<side;++x)lock[y][x]=colors[level];}
    for(int face=0;face<6;++face) {
      NGfx::CTextureLock<NGfx::SPixel8888> lock(cube,static_cast<NGfx::EFace>(face),level,NGfx::INPLACE);
      for(int y=0;y<side;++y)for(int x=0;x<side;++x)lock[y][x]=colors[level];
    }
  }
  auto mipQuad=Quad(-.15625f,.15625f,.15625f,-.15625f,.5f);
  NGfx::CRenderContext context;CTransformStack identity;identity.Init();context.SetTransform(identity.Get());
  context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);context.SetAlphaCombine(NGfx::COMBINE_NONE);
  context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);
  auto mixed=[](const CArray2D<NGfx::SPixel8888>& image,const NGfx::SPixel8888* palette) {
    int result=0;
    for(int y=58;y<70;++y)for(int x=58;x<70;++x) {
      const auto& pixel=image[y][x];bool match=false;
      for(int i=0;i<7;++i)match|=abs(int(pixel.r)-int(palette[i].r))<=3 && abs(int(pixel.g)-int(palette[i].g))<=3 && abs(int(pixel.b)-int(palette[i].b))<=3;
      if(!match)++result;
    }
    return result;
  };
  auto capture=[&](bool useCube,bool point) {
    context.SetScreenRT();context.ClearBuffers(0xff000000);
    if(useCube)context.SetTexture(0,cube);else context.SetTexture(0,ordinary,point);
    Draw(context,mipQuad);CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);return mixed(image,colors);
  };
  const int ordinaryMixed=capture(false,false);
  if(ordinaryMixed==0) {std::fprintf(stderr,"ordinary trilinear mip control produced no interpolated colors\n");return 251;}
  const int cubeMixed=capture(true,false);
  std::printf("native cube mip filtering: ordinaryMixed=%d cubeMixed=%d expectedCubeMixed=0\n",ordinaryMixed,cubeMixed);std::fflush(stdout);
  if(cubeMixed!=0) {std::fprintf(stderr,"cube sampling inherited ordinary trilinear mip interpolation\n");return 252;}
  const int restoredMixed=capture(false,false),pointMixed=capture(false,true),cubeAgainMixed=capture(true,false);
  if(restoredMixed==0 || pointMixed!=0 || cubeAgainMixed!=0)return 253;
  NGlobal::SetVar("gfx_anisotropic_filter",4);
  const int anisotropicPointMixed=capture(false,true),anisotropicCubeMixed=capture(true,false);
  std::printf("native anisotropy4 control: point2DMixed=%d cubeMixed=%d expected=0,0\n",anisotropicPointMixed,anisotropicCubeMixed);std::fflush(stdout);
  if(anisotropicPointMixed!=0 || anisotropicCubeMixed!=0)return 255;
  std::printf("native sampler switches: restored2DMixed=%d point2DMixed=%d cubeAgainMixed=%d; anisotropy4 cube control passed\n",
    restoredMixed,pointMixed,cubeAgainMixed);
  CObj<NGfx::CCubeTexture> checker=NGfx::MakeCubeTexture(64,1,NGfx::SPixel8888::ID,NGfx::REGULAR);
  for(int face=0;face<6;++face) {
    NGfx::CTextureLock<NGfx::SPixel8888> lock(checker,static_cast<NGfx::EFace>(face),0,NGfx::INPLACE);
    for(int y=0;y<64;++y)for(int x=0;x<64;++x) {const int color=(x&1)?255:0;lock[y][x]=NGfx::SPixel8888(color,color,color,255);}
  }
  context.SetTexture(0,ordinary,true);context.SetTexture(0,checker);context.ClearBuffers(0xff000000);
  Draw(context,Quad(-1,1,1,-1,.5f));CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(!Color(image,96,64,128,128,128))return 254;
  std::printf("native cube sampler transitions: ordinary linear/point restored; cube keeps bilinear texels and nearest mip\n");
  return 0;
}

int RunReleasedTextureCopy() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 400;
  auto fill=[](NGfx::CTexture* texture,NGfx::SPixel8888 color) {
    NGfx::CTextureLock<NGfx::SPixel8888> lock(texture,0,NGfx::INPLACE);
    for(int y=0;y<lock.GetYSize();++y)for(int x=0;x<lock.GetXSize();++x)lock[y][x]=color;
  };
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);
  auto screen=Quad(-1,1,1,-1,0.5f);
  auto center=[&](NGfx::CTexture* texture,int r,int g,int b) {
    context.ClearBuffers(0xff000000);context.SetTexture(0,texture);Draw(context,screen);
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);return Color(image,64,64,r,g,b);
  };
  // A loaded texture keeps its texels on the GPU once its CPU copy is released.
  CObj<NGfx::CTexture> loaded=NGfx::MakeTexture(64,64,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  fill(loaded,NGfx::SPixel8888(255,0,0,255));
  const auto before=NGfx::TextureCopyStats();
  NGfx::ReleaseCpuCopy(loaded);
  const auto released=NGfx::TextureCopyStats();
  if(before.heldBytes-released.heldBytes!=64*64*4 || released.releasedBytes-before.releasedBytes!=64*64*4)return 401;
  if(!center(loaded,255,0,0))return 402;
  // A later write breaks the loader contract: it is counted and the GPU texels stay intact.
  fill(loaded,NGfx::SPixel8888(0,255,0,255));
  const auto locked=NGfx::TextureCopyStats();
  if(locked.lockedAfterRelease!=released.lockedAfterRelease+1 || locked.heldBytes!=released.heldBytes)return 403;
  if(!center(loaded,255,0,0))return 404;
  // Shared 2D atlases and render targets are written again later and keep their copies.
  CObj<NGfx::CTexture> atlas=NGfx::MakeTexture(32,32,1,NGfx::SPixel8888::ID,NGfx::TEXTURE_2D,NGfx::CLAMP);
  CObj<NGfx::CTexture> target=NGfx::MakeTexture(16,16,1,NGfx::SPixel8888::ID,NGfx::TARGET,NGfx::CLAMP);
  fill(atlas,NGfx::SPixel8888(0,0,255,255));
  const auto shared=NGfx::TextureCopyStats();
  NGfx::ReleaseCpuCopy(atlas);NGfx::ReleaseCpuCopy(target);
  if(NGfx::TextureCopyStats().releasedBytes!=shared.releasedBytes)return 405;
  // Cube maps from files are released as a whole.
  CObj<NGfx::CCubeTexture> cube=NGfx::MakeCubeTexture(16,1,NGfx::SPixel8888::ID,NGfx::REGULAR);
  for(int face=0;face<6;++face) {
    NGfx::CTextureLock<NGfx::SPixel8888> lock(cube,static_cast<NGfx::EFace>(face),0,NGfx::INPLACE);
    for(int y=0;y<16;++y)for(int x=0;x<16;++x)lock[y][x]=NGfx::SPixel8888(255,255,255,255);
  }
  const auto cubeBefore=NGfx::TextureCopyStats();
  NGfx::ReleaseCpuCopy(cube);
  if(NGfx::TextureCopyStats().releasedBytes-cubeBefore.releasedBytes!=6*16*16*4)return 406;
  std::printf("released texture copies: GPU texels kept, late writes counted and ignored, atlases and targets kept\n");
  return 0;
}

int RunLowRamCombiner() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 200;
  NGlobal::SetVar("gfx_antialiasing",0);
  struct ResetLowRam { ~ResetLowRam() { NGlobal::SetVar("gfx_low_ram",0); } } reset;
  for(auto lighting:{NGScene::LT_NONE,NGScene::LT_POSITION})
    for(auto usage:{NGScene::CT_STATIC,NGScene::CT_DYNAMIC}) {
      NGlobal::SetVar("gfx_low_ram",0);
      NGScene::CObjectInfo::SData data;
      for(auto position:{CVec3(-.5f,.5f,.5f),CVec3(.5f,.5f,.5f),
                         CVec3(.5f,-.5f,.5f),CVec3(-.5f,-.5f,.5f)}) {
        NGScene::SVertex vertex{};vertex.pos=position;data.verts.push_back(vertex);
      }
      data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});
      CObj<NGScene::CObjectInfo> mesh=new NGScene::CObjectInfo;mesh->AssignFast(data);
      CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
      CObj<NGScene::IMaterial> material=NGScene::CreateMaterial(CVec3(1,1,1));
      CObj<NGScene::CNonePart> part=new NGScene::CNonePart(node,material,NGScene::SFullGroupInfo());
      CObj<NGScene::CAutomaticCombiner> parts=new NGScene::CAutomaticCombiner;parts->AddPart(part);
      CObj<LowRamCombinerProbe> combiner=new LowRamCombinerProbe(parts,lighting,usage);
      combiner->Prepare();
      if(part->xformedPositions.size()!=4 ||
         (lighting==NGScene::LT_NONE && part->gfxData.empty()))return 201;
      const CVec3 minimum=part->vBVMin,maximum=part->vBVMax;
      CTransformStack identity;identity.Init();
      NGfx::CRenderContext context;
      context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);
      context.SetDepth(NGfx::DEPTH_NONE);context.SetAlphaCombine(NGfx::COMBINE_NONE);
      context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
      context.SetVSConst(16,CVec4(.25f,.5f,.75f,1));
      auto capture=[&](CArray2D<NGfx::SPixel8888>* image) {
        context.ClearBuffers(0xff000000);Draw(context,combiner->Rebuild());
        NGfx::MakeScreenShot(image,false);
      };
      CArray2D<NGfx::SPixel8888> reference,image;capture(&reference);
      if(!Color(reference,64,64,64,128,191) || !Color(reference,8,8,0,0,0))return 202;
      std::printf("combiner control lighting=%d usage=%d: real uploaded quad, CPU capacities=%zu/%zu\n",
                  int(lighting),int(usage),part->xformedPositions.capacity(),part->gfxData.capacity());
      std::fflush(stdout);
      NGlobal::SetVar("gfx_low_ram",1);
      for(int rebuild=0;rebuild<3;++rebuild) {
        capture(&image);
        if(part->xformedPositions.capacity()!=0 || part->gfxData.capacity()!=0) {
          std::fprintf(stderr,"low-RAM retains CPU capacity after upload: positions=%zu graphics=%zu\n",
                       part->xformedPositions.capacity(),part->gfxData.capacity());return 203;
        }
        for(int y=0;y<128;++y)for(int x=0;x<128;++x)
          if(reference[y][x].color!=image[y][x].color)return 204;
        if(part->vBVMin!=minimum || part->vBVMax!=maximum)return 205;
      }
      // No geometry/provider update or explicit position transform here:
      // dropped CPU data must be restored by the native Recalc itself.
      NGlobal::SetVar("gfx_low_ram",0);capture(&image);
      if(part->xformedPositions.size()!=4 ||
         (lighting==NGScene::LT_NONE && part->gfxData.empty()))return 206;
      for(int y=0;y<128;++y)for(int x=0;x<128;++x)
        if(reference[y][x].color!=image[y][x].color)return 207;
      NGfx::CGeometry* uploaded=combiner->Geometry();
      combiner->FreeMemory();combiner->FreeMemory();
      if(part->xformedPositions.capacity() || part->gfxData.capacity() ||
         combiner->Geometry()!=uploaded)return 208;
      capture(&image);
      for(int y=0;y<128;++y)for(int x=0;x<128;++x)
        if(reference[y][x].color!=image[y][x].color)return 209;
      // Empty geometry takes an early return before any GPU buffer lock.
      NGlobal::SetVar("gfx_low_ram",1);
      NGScene::CObjectInfo::SData empty;mesh->AssignFast(empty);combiner->Prepare();
      if(combiner->Geometry() || part->xformedPositions.capacity() || part->gfxData.capacity())return 210;
      mesh->AssignFast(data);combiner->Prepare();capture(&image);
      if(part->xformedPositions.capacity() || part->gfxData.capacity())return 211;
      for(int y=0;y<128;++y)for(int x=0;x<128;++x)
        if(reference[y][x].color!=image[y][x].color)return 212;
    }
  std::puts("low-RAM native combiner: static/dynamic mesh/position upload, cache release, repeated rebuild and exact pixels restored");
  return 0;
}
int RunStationaryFog() {
  using namespace NGScene;
  // Fix the noise field for paired GPU runs; this seed belongs only to this fixture.
  GlobalGameRandom().SeedForHarness(42);
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 213;
  NGlobal::SetVar("gfx_antialiasing",0);
  CObjectInfo::SData data;
  for(auto position:{CVec3(-1,1,2),CVec3(1,1,2),CVec3(1,-1,2),CVec3(-1,-1,2)}) {
    SVertex vertex{};vertex.pos=position;
    NGfx::CalcCompactVector(&vertex.normal,CVec3(0,0,-1));data.verts.push_back(vertex);
  }
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3),STriangle(2,1,0),STriangle(3,2,0)});
  CObj<CObjectInfo> mesh=new CObjectInfo;mesh->AssignFast(data);
  CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  CObj<IMaterial> material=CreateMaterial(CVec3(.25f,.5f,.75f));
  CObj<CGScene> scene=new CGScene(0);
  CObj<CObjectBase> geometry=scene->CreateGeometry(node,material,SFullGroupInfo());
  if(!geometry)return 214;
  CTransformStack transform;transform.MakeProjective(1.f,90,.1f,100);
  NGfx::CRenderContext context;auto base=Quad(-1,1,1,-1,2);
  SFogParams fog{};fog.fDist=10;fog.fDistStart=0;fog.fHeight=5;fog.fDensity=.2f;
  fog.vFogColor=CVec3(1,0,0);fog.vWaterColor=CVec3(0,0,1);fog.fVapourNoiseParam=.5f;
  auto capture=[&](EFogMode mode,CArray2D<NGfx::SPixel8888>* image) {
    context.SetScreenRT();context.ClearBuffers(0xff000000);
    context.SetTransform(transform.Get());context.SetCulling(NGfx::CULL_NONE);
    context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);
    context.SetAlphaCombine(NGfx::COMBINE_NONE);context.SetColorWrite(NGfx::COLORWRITE_ALL);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
    context.SetVSConst(16,CVec4(.25f,.5f,.75f,1));Draw(context,base);
    scene->Draw(&transform,&transform,&context,MakeSelectAll(),RP_FASTEST,mode,fog,HSR_NONE,TRM_NONE,nullptr);
    NGfx::MakeScreenShot(image,false);
  };
  auto differences=[](const CArray2D<NGfx::SPixel8888>& a,const CArray2D<NGfx::SPixel8888>& b) {
    int count=0;for(int y=0;y<128;++y)for(int x=0;x<128;++x)if(a[y][x].color!=b[y][x].color)++count;
    return count;
  };
  CArray2D<NGfx::SPixel8888> clear,reference,image;
  capture(FOG_NONE,&clear);capture(FOG_PERVERTEX,&reference);
  const int fogPixels=differences(clear,reference);
  if(fogPixels<500) {
    std::fprintf(stderr,"stationary fog fixture did not render actual scene fog: changed=%d\n",fogPixels);return 215;
  }
  std::printf("stationary fog native scene control: static fog changes %d pixels\n",fogPixels);std::fflush(stdout);
  fog.fVapourSpeed=1;fog.fVapourSwitchTime=2;fog.fTime=1;capture(FOG_DYNAMIC,&image);
  const int movingPixels=differences(reference,image);
  std::printf("moving vapour native control: seed=42 changed=%d pixels\n",movingPixels);std::fflush(stdout);
  if(movingPixels<100)return 216;
  std::puts("moving dynamic vapour remains distinct from the static lookup");std::fflush(stdout);
  fog.fVapourSpeed=0;
  for(float switchTime:{0.f,2.f})for(float time:{0.f,1.f,7.f}) {
    fog.fVapourSwitchTime=switchTime;fog.fTime=time;capture(FOG_DYNAMIC,&image);
    const int changed=differences(reference,image);
    if(changed) {
      std::fprintf(stderr,"stationary vapour diverges from static fog: switch=%g time=%g pixels=%d\n",
                   switchTime,time,changed);return 217;
    }
  }
  std::puts("stationary vapour uses static lookup for zero/positive switch time; exact pixels at times0/1/7");
  return 0;
}
int RunSelectionStencil() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 190;
  NGlobal::SetVar("gfx_antialiasing",0);
  NGScene::CObjectInfo::SData data;
  const CVec3 positions[]={CVec3(-.25f,.25f,.5f),CVec3(.25f,.25f,.5f),CVec3(.25f,-.25f,.5f),CVec3(-.25f,-.25f,.5f)};
  for(const auto& position:positions) {
    NGScene::SVertex vertex{};vertex.pos=position;
    CVec3 normal(position.x,position.y,0);Normalize(&normal);
    NGfx::CalcCompactVector(&vertex.normal,normal);
    NGfx::CalcCompactVector(&vertex.texU,CVec3(1,0,0));NGfx::CalcCompactVector(&vertex.texV,CVec3(0,1,0));
    data.verts.push_back(vertex);
  }
  // Both windings exercise the silhouette culling and overlapping outline
  // triangles. A second real selection must not add the outline colour twice.
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3),STriangle(2,1,0),STriangle(3,2,0)});
  CObj<NGScene::CObjectInfo> mesh=new NGScene::CObjectInfo;mesh->AssignFast(data);
  CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  CObj<NGScene::IMaterial> material=NGScene::CreateMaterial(CVec3(1,1,1));
  CObj<NGScene::CNonePart> part=new NGScene::CNonePart(node,material,NGScene::SFullGroupInfo());
  CObj<NGScene::CCombinedPart> owner=new NGScene::CCombinedPart(nullptr,NGScene::CCombinedPart::CP_NORMAL,0);
  owner->GetCombiner()->AddPart(part);part->pOwner=owner;owner->UpdatePartInfo();
  CObj<NGScene::CGScene> scene=new NGScene::CGScene(0);
  CObj<CObjectBase> selection=scene->CreateSelection(part,CVec4(.25f,.5f,.125f,1));
  CObj<CObjectBase> overlap=scene->CreateSelection(part,CVec4(.25f,.5f,.125f,1));
  if(!selection || !overlap)return 191;
  CTransformStack transform;transform.MakeParallel(2,2,0,1);
  CTransformStack identity;identity.Init();
  NGfx::CRenderContext context;
  auto full=Quad(-1,1,1,-1,.5f);
  CArray2D<NGfx::SPixel8888> reference,image;
  for(int lighting:{0,0x80,0x40,0xc0,1}) {
    MarkNewDGFrame();owner->GetGeometryInfo()->pVertices.Refresh();
    context.SetStencil(NGfx::STENCIL_NONE);context.ClearBuffers(0xff000000);
    context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
    context.SetAlphaCombine(NGfx::COMBINE_NONE);context.SetColorWrite(NGfx::COLORWRITE_NONE);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.SetVSConst(16,CVec4(0,0,0,1));
    context.SetStencil(NGfx::STENCIL_WRITE,lighting);Draw(context,full);
    context.SetTransform(transform.Get());
    (scene.GetPtr()->*SelectionPass(SelectionPassAccess{}))(&transform,&context,NGScene::MakeSelectAll());
    NGfx::MakeScreenShot(&image,false);
    if(!lighting) {
      int lit=0;
      for(int y=0;y<128;++y)for(int x=0;x<128;++x)if(image[y][x].g>20) {
        ++lit;
        if(!Color(image,x,y,64,128,32))return 192;
      }
      if(lit<40 || lit>512 || !Color(image,64,64,0,0,0)) {
        std::fprintf(stderr,"selection fixture has no isolated actual mesh outline: pixels=%d\n",lit);return 193;
      }
      reference=image;
      std::printf("actual scene selection control: outline pixels=%d, overlapping mesh rendered once\n",lit);
    } else {
      for(int y=0;y<128;++y)for(int x=0;x<128;++x)if(image[y][x].color!=reference[y][x].color) {
        std::fprintf(stderr,"selection outline changed over lighting stencil 0x%x at %d,%d: expected %08x, got %08x\n",lighting,x,y,reference[y][x].color,image[y][x].color);
        return 194;
      }
    }
  }
  std::puts("actual scene selection silhouette, overlapping outlines and lighting stencil 0/80/40/c0/1 passed");
  return 0;
}
int RunShadowPcf() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 140;
  NGlobal::SetVar("gfx_antialiasing",0);
  CObj<NGfx::CTexture> map=NGfx::MakeTexture(32,32,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(map,0,NGfx::INPLACE);
    for(int y=0;y<32;++y)for(int x=0;x<32;++x)
      lock[y][x]=x>y/2+8?NGfx::SPixel8888(255,0,0,255):NGfx::SPixel8888(0,0,0,255);}
  auto geometry=Quad(-1-1.0f/128,1+1.0f/128,1-1.0f/128,-1+1.0f/128,.5f);
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsDirectionalTestSmoothed);context.SetPixelShader(psShadowTestSmoothed);
  context.SetVSConst(4,CVec4(0,.5f,0,0));context.SetVSConst(16,CVec4(0,0,0,.5f));
  context.SetVSConst(19,CVec4(0,1,1,0));
  context.SetVSConst(25,CVec4(.5f,0,0,.5f));context.SetVSConst(26,CVec4(0,-.5f,0,.5f));
  context.SetVSConst(28,CVec4(0,0,0,1));
  context.SetPSConst(0,CVec4(1,0,0,0));context.SetPSConst(1,CVec4(.2f,.2f,.2f,124/256.f));
  context.SetTexture(0,map,true);
  CArray2D<NGfx::SPixel8888> hard,soft,restored;
  context.SetPSConst(2,CVec4(0,0,0,0));context.ClearBuffers(0);Draw(context,geometry);NGfx::MakeScreenShot(&hard,false);
  context.SetPSConst(2,CVec4(0,0,1,0));context.ClearBuffers(0);Draw(context,geometry);NGfx::MakeScreenShot(&soft,false);
  int fractional=0;
  for(int y=8;y<120;++y)for(int x=8;x<120;++x) {
    if(hard[y][x].r!=51 && hard[y][x].r!=255)return 141;
    if(soft[y][x].r>51 && soft[y][x].r<255)++fractional;
    if(soft[y][x].a!=hard[y][x].a)return 142;
  }
  if(fractional<100 || !Color(soft,8,64,255,255,255) || !Color(soft,120,64,51,51,51))return 143;
  context.SetPSConst(2,CVec4(0,0,0,0));context.ClearBuffers(0);Draw(context,geometry);NGfx::MakeScreenShot(&restored,false);
  for(int y=0;y<128;++y)for(int x=0;x<128;++x)if(restored[y][x].color!=hard[y][x].color)return 144;
  // A steep receiver plane stored in the map must remain lit. Testing every tap
  // against the center depth would incorrectly self-shadow half of this plane.
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(map,0,NGfx::INPLACE);
    for(int y=0;y<32;++y)for(int x=0;x<32;++x)
      lock[y][x]=NGfx::SPixel8888(int((.3f+.4f*(x+.5f)/32)*255+.5f),0,0,255);}
  context.SetVSConst(16,CVec4(.2f,0,0,.5f));context.SetPSConst(2,CVec4(0,0,1,0));
  context.ClearBuffers(0);Draw(context,geometry);NGfx::MakeScreenShot(&soft,false);
  for(int y=8;y<120;++y)for(int x=8;x<120;++x)if(soft[y][x].r!=255)return 145;
  printf("Shadow PCF: %d fractional edge pixels, lit/shadow interiors and alpha preserved, exact off restoration, sloped receiver remains lit\n",fractional);
  return 0;
}
int RunSpecularProjection() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 150;
  NGlobal::SetVar("gfx_antialiasing",0);
  CObj<NGfx::CTexture> white=NGfx::MakeTexture(1,1,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(white,0,NGfx::INPLACE);lock[0][0]=NGfx::SPixel8888(255,255,255,255);}
  CObj<NGfx::CTexture> shadow=NGfx::MakeTexture(128,128,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(shadow,0,NGfx::INPLACE);
    for(int y=0;y<128;++y)for(int x=0;x<128;++x) {
      const int value=((x/16+y/16)%2)?48:200;
      lock[y][x]=NGfx::SPixel8888(value,value,value,255);
    }}
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);
  context.SetVSConst(7,CVec4(.5f,-.5f,.5f+.5f/128,.5f+.5f/128));
  int checked=0;
  // The two real material shaders must sample the shadow under THIS pixel,
  // including perspective (varying W), zoom and camera translation. A missing
  // _dw modifier instead scales/wraps the mask and extinguishes whole panels.
  for(bool textured:{false,true})for(float distance:{2.f,5.f,18.f})for(float pan:{-.17f,0.f,.23f}) {
    const CVec4 projection[]={CVec4(distance*1.3f,0,0,pan),CVec4(0,distance*1.3f,0,0),
                             CVec4(0,0,0,distance*.5f),CVec4(.23f,-.11f,0,distance)};
    context.SetVSConst(10,projection,4);
    auto geometry=Quad(-1,1,1,-1,.5f);
    context.SetDepth(NGfx::DEPTH_NORMAL);context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
    context.SetVSConst(16,CVec4(0,0,0,1));context.ClearBuffers(0xff000000);Draw(context,geometry);
    context.SetDepth(NGfx::DEPTH_EQUAL);
    context.SetVertexShader(textured?vsFullPPTexSpecular:vsFullPPSpecular);
    context.SetPixelShader(textured?psFullPerPixelTexSpecular:psFullPerPixelSpecular);
    context.SetVSConst(17,CVec4(1,1,1,1));
    context.SetTexture(0,white,true);context.SetTexture(1,white);
    context.SetTexture(2,textured?white.GetPtr():shadow.GetPtr(),true);
    if(textured)context.SetTexture(3,shadow,true);
    Draw(context,geometry);
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
    for(int y=16;y<112;++y)for(int x=16;x<112;++x) {
      const int value=((x/16+y/16)%2)?48:200;
      if(!Color(image,x,y,value,value,value)) {
        fprintf(stderr,"Specular projection: textured=%d distance=%g pan=%g\n",textured,distance,pan);return 151;
      }
      ++checked;
    }
    NGfx::Flip();
  }
  printf("Specular projection: color/textured materials, varying perspective W, three zooms and three pans, %d shadow-mask pixels matched at exact depth\n",checked);
  return NGfx::pDevice->Healthy()?0:152;
}
int RunIndexRing() {
  const bool originalBan=NGfx::bBan32BitIndices;
  struct RestorePath { bool original; ~RestorePath(){NGfx::bBan32BitIndices=original;} } restore{originalBan};
  for(bool wide:{false,true}) {
  NGfx::bBan32BitIndices=!wide;
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 120;
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  auto& perf=S2Perf::Get();perf.file=std::tmpfile();if(!perf.file)return 121;
  struct StopCapture { ~StopCapture(){S2Perf::Stop();} } stop;
  S2Perf::Begin();
  auto quad=[](float left,float right) {
    CObj<NGfx::CGeometry> geometry;
    NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> update(&geometry,4);
    NGfx::SGeomVecFull data[4]{};
    const CVec3 positions[]={CVec3(left,1,.5f),CVec3(right,1,.5f),CVec3(right,-1,.5f),CVec3(left,-1,.5f)};
    for(int i=0;i<4;++i)data[i].pos=positions[i];
    update.Write(0,4,data);return geometry;
  };
  auto left=quad(-1,0),right=quad(0,1);
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(1,0,0,1));Draw(context,left);
  NGfx::NextFrameBuffes(true); // cache aging inside the same GPU frame
  // Degenerate triangles exercise real legacy submissions without adding
  // hundreds of thousands of fullscreen fragments to this regression.
  std::vector<STriangle> filler(65536,STriangle(0,0,0));
  context.DrawPrimitive(left,NGfx::STriangleList(filler.data(),65536,0));
  if(perf.ibRenames!=1)return 122; // 768 KB fits without replacing a used bank
  for(int pass=0;pass<20;++pass) {
    for(unsigned i=0;i<filler.size();++i) {
      const unsigned index=(i/5000+pass)%4;
      filler[i]=STriangle(index,index,index);
    }
    context.DrawPrimitive(right,NGfx::STriangleList(filler.data(),int(filler.size()),0));
  }
  if(perf.ibRenames<2)return 123; // force wrap and preserve the early red draw
  context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,right);
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 124;
  NGfx::Flip();S2Perf::Begin();
  left=quad(-1,0);right=quad(0,1);
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(0,0,1,1));Draw(context,left);
  context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,right);
  NGfx::MakeScreenShot(&image,false);
  if(perf.ibRenames || !Color(image,32,64,0,0,255) || !Color(image,96,64,0,255,0))return 125;
  std::printf("%d-bit index ring: cache aging does not rewind, 65536 triangles without rename, forced multi-MB wrap preserves early draw, next frame reuses the GPU bank; pixels passed\n",wide?32:16);
  if(!NGfx::pDevice->Healthy())return 126;
  }
  return 0;
}
int RunPartialGeometry() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 100;
  CObj<NGfx::CGeometry> geometry;
  NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> update(&geometry,256);
  std::vector<NGfx::SGeomVecFull> data(256);
  auto quad=[&](int first,float left,float right) {
    const CVec3 positions[]={CVec3(left,1,.5f),CVec3(right,1,.5f),CVec3(right,-1,.5f),CVec3(left,-1,.5f)};
    for(int i=0;i<4;++i)data[first+i].pos=positions[i];
  };
  quad(0,-1,0);quad(128,0,1);update.Write(0,256,data.data());
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  auto draw=[&](int first,const CVec4& color) {
    STriangle triangles[]={STriangle(first,first+1,first+2),STriangle(first,first+2,first+3)};
    context.SetVSConst(16,color);context.DrawPrimitive(geometry,NGfx::STriangleList(triangles,2,0));
  };
  CArray2D<NGfx::SPixel8888> image;
  context.ClearBuffers(0xff000000);draw(0,CVec4(1,0,0,1));draw(128,CVec4(0,1,0,1));
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 101;
  auto& perf=S2Perf::Get();perf.file=std::tmpfile();if(!perf.file)return 102;
  struct StopCapture { ~StopCapture(){S2Perf::Stop();} } stop;
  S2Perf::Begin();
  // A retained mesh stays alive through pool rotation. Unchanged parts must
  // neither pack vertices nor send a vertex update to the GPU.
  NGfx::Flip();auto* identity=geometry.GetPtr();
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&geometry,132);
   if(identity!=geometry.GetPtr())return 103;
   next.Write(0,4,data.data());next.Write(128,4,data.data()+128);}
  context.ClearBuffers(0xff000000);draw(0,CVec4(1,0,0,1));draw(128,CVec4(0,1,0,1));
  NGfx::MakeScreenShot(&image,false);
  if(perf.gpuVBUpdates || perf.packedVertices || perf.partialCopiedBytes ||
     perf.partialSkippedBytes!=8*sizeof(data[0]))return 104;
  S2Perf::Begin();quad(128,.25f,.75f);update.Write(128,4,data.data()+128);
  context.ClearBuffers(0xff000000);draw(0,CVec4(1,0,0,1));draw(128,CVec4(0,1,0,1));
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0) || !Color(image,120,64,0,0,0) ||
     perf.gpuVBUpdates!=1 || !perf.packedVertices || perf.packedVertices>256 || perf.partialCopiedBytes!=4*sizeof(data[0]))return 105;
  // An overwrite after an earlier draw must retain that draw's snapshot.
  context.ClearBuffers(0xff000000);draw(0,CVec4(1,0,0,1));
  quad(0,0,1);update.Write(0,4,data.data());draw(0,CVec4(0,0,1,1));
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,0,255))return 106;
  // Capacity growth and format changes replace the object; shrinking retains it.
  CObj<NGfx::CGeometry> grown=geometry;
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&grown,513);
   if(grown.GetPtr()==geometry.GetPtr())return 107;}
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecNT1> next(&grown,4);
   if(grown->GetGeometryFormatID()!=NGfx::SGeomVecNT1::ID)return 108;}
  if(!NGfx::SetMode(NGfx::SVideoMode(256,128,32,NGfx::WINDOWED),targets))return 109;
  context.SetScreenRT();quad(0,-1,0);
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&geometry,132);next.Write(0,132,data.data());}
  context.ClearBuffers(0xff000000);draw(0,CVec4(1,0,0,1));draw(128,CVec4(0,1,0,1));
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,64,64,255,0,0) || !Color(image,192,64,0,255,0))return 110;
  NGfx::Done3D();
  if(!NGfx::Init3D(static_cast<HWND>(S2Platform::NativeWindow())) ||
     !NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 111;
  context.SetScreenRT();quad(0,0,1);
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&geometry,132);next.Write(0,132,data.data());}
  context.ClearBuffers(0xff000000);draw(0,CVec4(0,0,1,1));
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,0,0,0) || !Color(image,96,64,0,0,255))return 112;
  bool rejected=false;try{NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&geometry,132);next.Write(131,2,data.data());}catch(const std::exception&){rejected=true;}
  if(!rejected)return 113;
  // Spill into another bank instead of evicting a mesh already used this frame.
  CObj<NGfx::CGeometry> largeA,largeB;
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&largeA,90000);
   quad(0,-1,0);next.Write(0,4,data.data());}
  {NGfx::CPartialGeometryUpdate<NGfx::SGeomVecFull> next(&largeB,90000);
   quad(0,0,1);next.Write(0,4,data.data());}
  if(!IsValid(largeA) || !IsValid(largeB) || largeA->GetVertexStream()==largeB->GetVertexStream())return 115;
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(1,0,0,1));Draw(context,largeA);
  context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,largeB);
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 116;
  std::printf("Partial geometry: exact pixels, zero unchanged uploads, changed range packing, pool rotation, same-frame snapshots, shrink/grow/format, resize/device epoch, invalid range, pool spill without live eviction passed\n");
  return NGfx::pDevice->Healthy()?0:114;
}
int RunGeometry() {
  NGfx::SRenderTargetsInfo targets;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 70;
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NONE);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  auto initial=Quad(-1,1,1,-1,.5f);Draw(context,initial);NGfx::Flip(); // apply legacy context state
  const D3DVERTEXELEMENT9 elements[]={{0,0,D3DDECLTYPE_FLOAT3,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},D3DDECL_END()};
  NGfx::BgfxDeclaration declaration(elements);
  NGfx::BgfxBuffer vertices(256*sizeof(CVec3)),indices(512*sizeof(uint16_t)),wideIndices(512*sizeof(uint32_t),true);
  struct Unbind {
    ~Unbind() {
      if(NGfx::pDevice) {NGfx::pDevice->SetStreamSource(0,nullptr,0,0);NGfx::pDevice->SetVertexDeclaration(nullptr);NGfx::pDevice->SetIndices(nullptr);}S2Perf::Stop();
    }
  } unbind;
  void* data=nullptr;
  auto writeQuad=[&](float left,float right) {
    vertices.Lock(0,4*sizeof(CVec3),&data,0);
    const CVec3 quad[]={CVec3(left,1,0.5f),CVec3(right,1,0.5f),CVec3(right,-1,0.5f),CVec3(left,-1,0.5f)};
    memcpy(data,quad,sizeof(quad));vertices.Unlock();
  };
  writeQuad(-1,0);
  indices.Lock(0,0,&data,0);const uint16_t order[]={0,1,2,0,2,3};memcpy(data,order,sizeof(order));indices.Unlock();
  auto& perf=S2Perf::Get();perf.file=std::tmpfile();if(!perf.file)return 71;S2Perf::Begin();
  auto first=vertices.VertexGPU(declaration,0,sizeof(CVec3),0,4);
  vertices.VertexGPU(declaration,0,sizeof(CVec3),0,4);
  NGfx::Flip();
  vertices.Lock(0,0,&data,D3DLOCK_READONLY);vertices.Unlock();vertices.VertexGPU(declaration,0,sizeof(CVec3),0,4);
  NGfx::Flip();
  if(perf.gpuVBUpdates!=1)return 72; // unchanged and readonly maps do not upload
  vertices.VertexGPU(declaration,0,sizeof(CVec3),0,4);
  vertices.Lock(0,0,&data,0);vertices.MarkWritten(8*sizeof(CVec3),sizeof(CVec3));
  static_cast<CVec3*>(data)[8]=CVec3(0,0,0);vertices.Unlock();
  auto disjoint=vertices.VertexGPU(declaration,0,sizeof(CVec3),8,1);
  if(first.idx!=disjoint.idx || perf.gpuRenames!=1)return 73; // same packed block, separate allocation
  context.ClearBuffers(0xff000000);
  NGfx::pDevice->SetStreamSource(0,&vertices,0,sizeof(CVec3));NGfx::pDevice->SetVertexDeclaration(&declaration);NGfx::pDevice->SetIndices(&indices);
  context.SetVSConst(16,CVec4(1,0,0,1));NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,4,0,2);
  writeQuad(0,1);context.SetVSConst(16,CVec4(0,1,0,1));NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,4,0,2);
  if(perf.gpuRenames!=3)return 74; // one initial VB, one initial IB, one renamed VB
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 75;
  // Index overwrite also preserves an earlier draw. Negative base uses the
  // normalized fallback; positive base and 32-bit indices bind the GPU bank.
  vertices.Lock(0,0,&data,0);
  const CVec3 quads[]={CVec3(-1,1,.5f),CVec3(0,1,.5f),CVec3(0,-1,.5f),CVec3(-1,-1,.5f),
                      CVec3(0,1,.5f),CVec3(1,1,.5f),CVec3(1,-1,.5f),CVec3(0,-1,.5f)};
  memcpy(data,quads,sizeof(quads));vertices.Unlock();
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(1,0,0,1));
  NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,4,0,2);
  indices.Lock(0,sizeof(order),&data,0);for(unsigned i=0;i<6;++i)static_cast<uint16_t*>(data)[i]=order[i]+4;indices.Unlock();
  context.SetVSConst(16,CVec4(0,1,0,1));NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,8,0,2);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 76;
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(0,0,1,1));
  NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,-4,0,4,0,2);
  wideIndices.Lock(0,0,&data,0);for(unsigned i=0;i<6;++i)static_cast<uint32_t*>(data)[i]=order[i];wideIndices.Unlock();
  NGfx::pDevice->SetIndices(&wideIndices);NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,4,0,4,0,2);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,32,64,0,0,255) || !Color(image,96,64,0,0,255))return 77;
  // Adjacent indexed draws merge only across identical state. Repeated writes
  // of the same constants must not introduce a false barrier.
  wideIndices.Lock(0,0,&data,0);for(unsigned i=0;i<6;++i){static_cast<uint32_t*>(data)[i]=order[i];static_cast<uint32_t*>(data)[6+i]=order[i]+4;}wideIndices.Unlock();
  context.ClearBuffers(0xff000000);unsigned merges=perf.drawMerges;
  NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,4,0,2);
  context.SetVSConst(16,CVec4(0,0,1,1));
  NGfx::pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,8,6,2);
  if(perf.drawMerges!=merges+1)return 79;
  NGfx::MakeScreenShot(&image,false);if(!Color(image,32,64,0,0,255) || !Color(image,96,64,0,0,255))return 80;
  vertices.Lock(0,0,&data,0);
  for(unsigned i=0;i<6;++i){static_cast<CVec3*>(data)[i]=quads[order[i]];static_cast<CVec3*>(data)[6+i]=quads[order[i]+4];}vertices.Unlock();
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(1,0,0,1));merges=perf.drawMerges;
  NGfx::pDevice->DrawPrimitive(D3DPT_TRIANGLELIST,0,1);NGfx::pDevice->DrawPrimitive(D3DPT_TRIANGLELIST,3,1);
  context.SetVSConst(16,CVec4(0,1,0,1)); // flush before changing the color
  NGfx::pDevice->DrawPrimitive(D3DPT_TRIANGLELIST,6,1);NGfx::pDevice->DrawPrimitive(D3DPT_TRIANGLELIST,9,1);
  if(perf.drawMerges!=merges+2)return 81;
  NGfx::MakeScreenShot(&image,false);if(!Color(image,32,64,255,0,0) || !Color(image,96,64,0,255,0))return 82;
  context.ClearBuffers(0xff000000);context.SetVSConst(16,CVec4(1,1,0,1));
  NGfx::pDevice->SetStreamSource(0,&vertices,6*sizeof(CVec3),sizeof(CVec3));
  NGfx::pDevice->DrawPrimitive(D3DPT_TRIANGLELIST,0,2);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,32,64,0,0,0) || !Color(image,96,64,255,255,0))return 85;
  // Stack resources must be unbound before their final owner goes away.
  NGfx::pDevice->SetStreamSource(0,nullptr,0,0);NGfx::pDevice->SetVertexDeclaration(nullptr);NGfx::pDevice->SetIndices(nullptr);
  // Existing CPU buffers can outlive a renderer instance. Rebuild their GPU
  // banks against the new epoch, never destroy a recycled handle from the old one.
  NGfx::Done3D();
  if(!NGfx::Init3D(static_cast<HWND>(S2Platform::NativeWindow())) ||
     !NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 83;
  S2Perf::Begin();vertices.VertexGPU(declaration,0,sizeof(CVec3),0,12);wideIndices.IndexGPU(0,12);
  NGfx::Flip();if(perf.gpuVBUpdates!=1 || perf.gpuIBUpdates!=1)return 84;
  S2Perf::Stop();
  std::printf("Geometry: unchanged/readonly reuse, disjoint pooled writes, same-frame VB/IB overwrite, 16/32-bit indices, signed base vertex, indexed/nonindexed batching, constant barriers, stream offset and device epoch passed\n");
  return NGfx::pDevice->Healthy()?0:78;
}
int RunPassStress() {
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=1;
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 90;
  CObj<NGfx::CTexture> a=NGfx::MakeTexture(16,16,1,NGfx::SPixel8888::ID,NGfx::TARGET,NGfx::CLAMP);
  CObj<NGfx::CTexture> b=NGfx::MakeTexture(16,16,1,NGfx::SPixel8888::ID,NGfx::TARGET,NGfx::CLAMP);
  NGfx::CRenderContext context;
  auto& perf=S2Perf::Get();perf.file=std::tmpfile();if(!perf.file)return 91;
  struct StopCapture {~StopCapture(){S2Perf::Stop();}} stop;
  NGlobal::SetVar("gfx_antialiasing",1);
  for(unsigned frame=0;frame<8;++frame) {
    S2Perf::Begin();
    for(unsigned pass=0;pass<700;++pass) {
      context.SetTextureRT(pass&1?a.GetPtr():b.GetPtr());context.ClearBuffers(0xffff0000);
      context.SetScreenRT();context.ClearBuffers(0xff0000ff);
      if(!NGfx::pDevice->Healthy())return 92;
    }
    NGfx::ApplySceneAntialiasing();NGfx::Flip();
    if(!NGfx::pDevice->Healthy() || perf.framebufferCreates>(frame==0?5u:0u))return 93;
  }
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(!Color(image,64,64,0,0,255))return 94;
  // A failed renderer still allows the save path to build its thumbnail.
  DWORD unknownShader[]={0xffffffff,0};NGfx::BgfxShader* shader=nullptr;
  if(NGfx::pDevice->CreateVertexShader(unknownShader,&shader)!=E_FAIL || shader)return 95;
  NGfx::MakeScreenShot(&image,false);
  if(image.GetXSize()!=128 || image.GetYSize()!=128 || !Color(image,64,64,0,0,0))return 96;
  CDGPtr<NGScene::CBilinearTexture> thumbnail=new NGScene::CBilinearTexture(image,320,200);
  thumbnail.Refresh();auto* data=thumbnail->GetValue();
  if(!data || !Color(data->mips.front(),319,199,0,0,0))return 97;
  std::printf("Pass stress: 1402 ordered views x 8 frames use five persistent framebuffer attachment sets; final pixels exact; failed-renderer save thumbnail passed\n");
  return 0;
}
int RunDisplay() {
  NGfx::SRenderTargetsInfo targets; targets.nRegisters=1;
  const int sizes[][2]={{1024,768},{1280,720},{1920,1080},{3440,1440},{3840,2160}};
  for(const auto& size:sizes) {
    if(!NGfx::SetMode(NGfx::SVideoMode(size[0],size[1],32,NGfx::WINDOWED),targets)) return 20;
    const auto& m=S2Platform::Display();
    int pw=0,ph=0; SDL_GetWindowSizeInPixels(S2Platform::Window(),&pw,&ph);
    if(pw!=m.pixelWidth || ph!=m.pixelHeight || m.CanvasWidth()<1023.99f || m.CanvasHeight()<767.99f) return 21;
    CObj<NUI::CWindow> root=new NUI::CWindow(NUI::SWindowInfo(0,NUI::SPoint(0,0),NUI::SPoint(1024,768),"desktop"));
    if(!CheckScrolledModelClip(root))return 181;
    CObj<NUI::CWindow> edge=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(900,700),NUI::SPoint(100,50)));
    edge->EnableAdaptiveLayout();
    const auto first=edge->GetPosition(); const auto second=edge->GetPosition();
    if(first.x!=900+root->GetSize().x-1024 || first.y!=700+root->GetSize().y-768 || first!=second ||
       !edge->HitTest(first.x+50,first.y+25) || edge->HitTest(first.x-1,first.y+25)) return 22;
    edge->SetPosition(first); edge->SetPosition(edge->GetPosition());
    if(edge->GetPosition()!=first) return 31;
    CObj<NUI::CWindow> panel=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(512,32),NUI::SPoint(512,564)));
    panel->SetLayoutAnchors(S2Display::Far,S2Display::Stretch);
    if(panel->GetPosition()!=NUI::SPoint(root->GetSize().x-512,32) ||
        panel->GetSize()!=NUI::SPoint(512,root->GetSize().y-204)) return 33;
    CObj<NUI::CWindow> form=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(0,0),NUI::SPoint(1024,768),"chargenUI"));
    CObj<NUI::CWindow> paper=new NUI::CWindow(NUI::SWindowInfo(form,NUI::SPoint(0,0),NUI::SPoint(1024,768),"background"));
    CObj<NUI::CWindow> field=new NUI::CWindow(NUI::SWindowInfo(form,NUI::SPoint(244,128),NUI::SPoint(200,32),"field"));
    field->EnableAdaptiveLayout();
    if(paper->GetSize()!=NUI::SPoint(1024,768) ||
        field->GetPosition()!=NUI::SPoint(paper->GetPosition().x+244,paper->GetPosition().y+128)) return 34;
    field->SetPosition(field->AuthoredToLayout(NUI::SPoint(260,130)));
    if(field->GetAuthoredPosition()!=NUI::SPoint(260,130)) return 35;
    field->SetPosition(field->AuthoredToLayout(NUI::SPoint(260,130)));
    if(field->GetAuthoredPosition()!=NUI::SPoint(260,130)) return 36;
    // A moved graphics field must open its popup below the new position,
    // aligned to the right edge, retaining its artwork and active hit area.
    CObj<NUI::CComboBox> combo=new NUI::CComboBox(NUI::SWindowInfo(form,NUI::SPoint(672,200),NUI::SPoint(256,18),"combo"));
    combo->EnableAdaptiveLayout();
    combo->SetSize(NUI::SPoint(153,18));
    combo->SetPosition(combo->AuthoredToLayout(NUI::SPoint(775,330)));
    auto popup=form->GetChildByID("list");
    popup->SetSize(NUI::SPoint(256,40));
    popup->SetStyle(NUI::STYLE_VISIBLE,true);
    combo->Update(0,nullptr);
    const auto popupPosition=combo->GetPosition()+NUI::SPoint(153-256,18);
    if(popup->GetPosition()!=popupPosition || popup->GetSize().x!=256 ||
        !popup->GetStyle(NUI::STYLE_ENABLED) || !popup->HitTest(popupPosition.x+75,popupPosition.y+20)) return 44;
    combo->SetStyle(NUI::STYLE_ENABLED,false);combo->Update(0,nullptr);
    if(popup->GetStyle(NUI::STYLE_ENABLED)) return 45;
    combo->SetStyle(NUI::STYLE_ENABLED,true);combo->Update(0,nullptr);
    if(!popup->GetStyle(NUI::STYLE_ENABLED)) return 46;
    CObj<NUI::CWindow> map=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(0,0),NUI::SPoint(1024,768),"globalmapUI"));
    CObj<NUI::CWindow> mapImage=new NUI::CWindow(NUI::SWindowInfo(map,NUI::SPoint(0,0),NUI::SPoint(1024,768),"background"));
    CObj<NUI::CWindow> zone=new NUI::CWindow(NUI::SWindowInfo(map,NUI::SPoint(217,190),NUI::SPoint(66,90),"northbritain"));
    zone->EnableAdaptiveLayout();
    if(mapImage->GetSize()!=NUI::SPoint(1024,768) ||
       zone->GetPosition()!=NUI::SPoint(mapImage->GetPosition().x+217,mapImage->GetPosition().y+190)) return 37;
    // Chapter gameplay coordinates must meet the same centered markers as input.
    CObj<NUI::CWindow> chapter=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(0,0),NUI::SPoint(1024,768),"chaptermapUI"));
    CObj<NUI::CWindow> view=new NUI::CWindow(NUI::SWindowInfo(chapter,NUI::SPoint(173,65),NUI::SPoint(678,610),"view"));
    view->EnableAdaptiveLayout();
    NUI::SPoint local;
    view->ScreenToClient(NUI::SPoint(410+S2UI::MapOffsetX(),300+S2UI::MapOffsetY()),&local);
    CObj<NUI::CWindow> mission=new NUI::CWindow(NUI::SWindowInfo(view,local,NUI::SPoint(69,69)));
    CObj<NUI::CWindow> encounter=new NUI::CWindow(NUI::SWindowInfo(view,NUI::SPoint(local.x+100,local.y),NUI::SPoint(49,49)));
    if(!mission->HitTest(420+S2UI::MapOffsetX(),310+S2UI::MapOffsetY()) ||
       !encounter->HitTest(520+S2UI::MapOffsetX(),310+S2UI::MapOffsetY())) return 42;
    CMemoryStream chapterWire;
    {CStructureSaver save(chapterWire,CStructureSaver::WRITE);save.Add(1,&chapter);}
    chapter=0;chapterWire.SetRMode();chapterWire.Seek(0);
    {CStructureSaver load(chapterWire,CStructureSaver::READ);load.Add(1,&chapter);}
    auto restoredView=chapter->GetChildByID("view");
    if(restoredView->GetPosition()!=NUI::SPoint(173+S2UI::MapOffsetX(),65+S2UI::MapOffsetY()) ||
       restoredView->GetSize()!=NUI::SPoint(678,610)) return 43;
    CObj<NUI::CWindow> hud=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(0,596),NUI::SPoint(1024,172),"unitpanel"));
    hud->EnableAdaptiveLayout();
    CObj<NUI::CWindow> info=new NUI::CWindow(NUI::SWindowInfo(hud,NUI::SPoint(0,36),NUI::SPoint(746,136),"infopanel_singleunit"));
    CObj<NUI::CWindow> tabs=new NUI::CWindow(NUI::SWindowInfo(hud,NUI::SPoint(0,0),NUI::SPoint(746,40),"unitstabbar"));
    CObj<NUI::CWindow> multi=new NUI::CWindow(NUI::SWindowInfo(hud,NUI::SPoint(0,36),NUI::SPoint(746,136),"infopanel_multipleunits"));
    CObj<NUI::CWindow> face=new NUI::CWindow(NUI::SWindowInfo(info,NUI::SPoint(16,16),NUI::SPoint(82,106),"face"));
    CObj<NUI::CWindow> commands=new NUI::CWindow(NUI::SWindowInfo(hud,NUI::SPoint(806,10),NUI::SPoint(214,102),"uniticonbar"));
    for(auto* child:{info.GetPtr(),tabs.GetPtr(),multi.GetPtr(),face.GetPtr(),commands.GetPtr()}) child->EnableAdaptiveLayout();
    if(hud->GetPosition()!=NUI::SPoint(0,root->GetSize().y-172) || hud->GetSize().x!=root->GetSize().x ||
        info->GetPosition()!=NUI::SPoint(0,36) || tabs->GetPosition()!=NUI::SPoint(0,0) ||
        multi->GetPosition()!=NUI::SPoint(0,36) || face->GetPosition()!=NUI::SPoint(16,16) ||
        commands->GetPosition().x!=root->GetSize().x-218) return 38;
    CMemoryStream hudWire;
    {CStructureSaver save(hudWire,CStructureSaver::WRITE);save.Add(1,&hud);}
    hud=0;hudWire.SetRMode();hudWire.Seek(0);
    {CStructureSaver load(hudWire,CStructureSaver::READ);load.Add(1,&hud);}
    if(!hud || hud->GetChildByID("infopanel_singleunit")->GetPosition()!=NUI::SPoint(0,36) ||
        hud->GetChildByID("unitstabbar")->GetPosition()!=NUI::SPoint(0,0) ||
        hud->GetChildByID("uniticonbar")->GetPosition().x!=root->GetSize().x-218) return 39;
    // Side-panel frames, text and doll viewports must move as one authored group.
    // The old independent anchors stretched the background and split the doll in two.
    for(const char* id:{"inventorypanel","characterpanel"}) {
      CObj<NUI::CWindow> panel=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(512,32),NUI::SPoint(512,564),id));
      panel->SetLayoutAnchors(S2Display::Far,S2Display::Stretch);
      CObj<NUI::CWindow> paper=new NUI::CWindow(NUI::SWindowInfo(panel,NUI::SPoint(0,0),NUI::SPoint(512,512)));
      CObj<NUI::CWindow> footer=new NUI::CWindow(NUI::SWindowInfo(panel,NUI::SPoint(0,512),NUI::SPoint(512,52)));
      CObj<NUI::CWindow> doll=new NUI::CWindow(NUI::SWindowInfo(panel,NUI::SPoint(296,62),NUI::SPoint(193,420),"unitview"));
      for(auto* child:{paper.GetPtr(),footer.GetPtr(),doll.GetPtr()}) child->EnableAdaptiveLayout();
      const int offset=(panel->GetSize().y-564)/2;
      if(paper->GetPosition()!=NUI::SPoint(0,offset) || paper->GetSize()!=NUI::SPoint(512,512) ||
          footer->GetPosition()!=NUI::SPoint(0,512+offset) || footer->GetSize()!=NUI::SPoint(512,52) ||
          doll->GetPosition()!=NUI::SPoint(296,62+offset) || doll->GetSize()!=NUI::SPoint(193,420)) return 40;
      CMemoryStream panelWire;
      {CStructureSaver save(panelWire,CStructureSaver::WRITE);save.Add(1,&panel);}
      panel=0;panelWire.SetRMode();panelWire.Seek(0);
      {CStructureSaver load(panelWire,CStructureSaver::READ);load.Add(1,&panel);}
      panel->SetLayoutAnchors(S2Display::Far,S2Display::Stretch);
      if(panel->GetChildByID("unitview")->GetPosition()!=NUI::SPoint(296,62+offset) ||
          panel->GetChildByID("unitview")->GetSize()!=NUI::SPoint(193,420)) return 41;
    }
    CObj<NUI::CWindow> fill=new NUI::CWindow(NUI::SWindowInfo(root,NUI::SPoint(0,0),NUI::SPoint(1024,768)));
    const auto fillSize=fill->GetSize(); fill->SetSize(fillSize); fill->SetSize(fill->GetSize());
    if(fill->GetSize()!=root->GetSize()) return 32;
    NGfx::CRenderContext rc; rc.ClearBuffers(0xff000000);
    CArray2D<NGfx::SPixel8888> image; NGfx::MakeScreenShot(&image,false);
    if(image.GetXSize()!=pw || image.GetYSize()!=ph) return 23;
    std::printf("surface %dx%d window %dx%d display=%.3f UI=%.3f layout/hit/readback passed\n",pw,ph,m.windowWidth,m.windowHeight,m.displayScale,m.uiScale);
  }
  if(!NGfx::SetMode(NGfx::SVideoMode(1024,768,32,NGfx::WINDOWED),targets)) return 24;
  CObj<NGScene::CFontInfo> font=NGScene::GetVectorFont(NGScene::SFont(24,"Arial"));
  if(!font || !font->IsVector()) return 25;
  CDGPtr<CPtrFuncBase<CFontFormatInfo>> format(font->GetFormatInfo()); format.Refresh();
  const int advance=format->GetValue()->GetChar(0x416).nWidth;
  CMemoryStream wire;
  { CStructureSaver save(wire,CStructureSaver::WRITE); save.Add(1,&font); }
  if(wire.GetSize()>4096) return 26;
  font=0; wire.SetRMode(); wire.Seek(0);
  { CStructureSaver load(wire,CStructureSaver::READ); load.Add(1,&font); }
  if(!font) return 27;
  format=font->GetFormatInfo(); format.Refresh();
  if(!font->IsVector() || format->GetValue()->GetChar(0x416).nWidth!=advance) return 28;
  CDGPtr<CPtrFuncBase<NGfx::CTexture>> texture(font->GetTexture()); texture.Refresh();
  NGfx::CRenderContext rc; rc.ClearBuffers(0xff000000); rc.SetAlphaCombine(NGfx::COMBINE_SMART_ALPHA);
  {
    NGfx::C2DQuadsRenderer quads(rc,NGfx::GetScreenRect(),NGfx::QRM_OVERWRITE);
    float x=16;
    for(const wchar_t c:std::wstring(L"AV English \u0420\u0443\u0441\u0441\u043a\u0438\u0439")) {
      const auto& g=format->GetValue()->GetChar(c);
      quads.AddRect(CTRect<float>(x+g.nA,16,x+g.nA+g.x2-g.x1,16+g.y2-g.y1),texture->GetValue(),CTRect<float>(g.x1,g.y1,g.x2,g.y2));
      x+=g.nA+g.nBC;
    }
    quads.Flush();
  }
  CArray2D<NGfx::SPixel8888> image; NGfx::MakeScreenShot(&image,false);
  int lit=0; for(int y=16;y<60;++y)for(int x=16;x<400;++x)if(image[y][x].r>100)++lit;
  if(lit<100) return 29;
  NGScene::ResetVectorFontDevice(); texture.Refresh();
  if(!texture->GetValue()) return 30;
  std::printf("English/Cyrillic vector atlas upload, descriptor serialization (%d bytes), metrics restoration and device generation passed, pixels=%d\n",wire.GetSize(),lit);
  NGScene::ClearVectorFonts(); return 0;
}

int RunFocusRestore() {
  SDL_ShowWindow(S2Platform::Window());
  SDL_RaiseWindow(S2Platform::Window());
  S2Platform::PumpEvents();
  const SDL_DisplayMode desktop=*SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(S2Platform::Window()));
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=1;targets.AddTex(16,1);
  for(auto mode:{NGfx::WINDOWED,NGfx::BORDERLESS,NGfx::FULL_SCREEN}) {
    const bool exclusive=mode==NGfx::FULL_SCREEN;
    if(!NGfx::SetMode(NGfx::SVideoMode(exclusive?desktop.w:800,exclusive?desktop.h:600,32,mode),targets))return 170;
#if defined(_WIN32)
    // A worker can wait for window messages from this very thread in Present.
    if(bgfx::getCaps()->supported & BGFX_CAPS_RENDERER_MULTITHREADED)return 171;
#endif
    for(int cycle=0;cycle<6;++cycle) {
      S2Platform::PumpEvents();
      {NGfx::CRenderContext frame;frame.ClearBuffers(0xff224466);NGfx::Flip();}
      SDL_MinimizeWindow(S2Platform::Window());SDL_SyncWindow(S2Platform::Window());S2Platform::PumpEvents();
      S2Platform::Delay(30);
      SDL_RestoreWindow(S2Platform::Window());SDL_RaiseWindow(S2Platform::Window());SDL_SyncWindow(S2Platform::Window());S2Platform::PumpEvents();
#if defined(__APPLE__)
      // The macOS window server restores asynchronously; give it time before the readback.
      // Other platforms restore synchronously, and a CI desktop may keep reporting the
      // minimized flag there, so the frame check below remains the actual assertion.
      for(int wait=0;wait<300 && (SDL_GetWindowFlags(S2Platform::Window())&(SDL_WINDOW_MINIMIZED|SDL_WINDOW_HIDDEN));++wait) {
        S2Platform::Delay(10);S2Platform::PumpEvents();
      }
#endif
      NGfx::CheckBackBufferSize();
      {NGfx::CRenderContext frame;frame.ClearBuffers(0xff224466);NGfx::Flip();}
      // Opening options takes a GPU readback after the restored frame.
      CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
      if(image.GetXSize()<128 || image.GetYSize()<128 || !Color(image,64,64,0x22,0x44,0x66))return 172;
    }
  }
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 173;
  std::puts("18 windowed/borderless/fullscreen minimize/restore cycles: presentation and options readback passed");
  return 0;
}

int RunCachedRendererContracts() {
  using namespace NGScene;
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=6;targets.AddTex(GetDepthTexResolution(),3);targets.AddCube(GetCLCubeResolution(),38);
  const int generation=NGfx::GetDeviceCreationID();
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets) || NGfx::GetDeviceCreationID()==generation)return 210;
  vector<CObj<CCubeTextureChannel>> leases;
  for(int i=0;i<152;++i){CObj<CCubeTextureChannel> lease=shadowMapsShare.AllocCubeChannel();if(!lease || !lease->pTexture || lease->nChannel!=(i%4))return 211;leases.push_back(lease);}
  const int masks[]={8,1,2,4};
  for(int i=0;i<4;++i)if(leases[i]->pTexture!=leases[0]->pTexture || leases[i]->GetWriteMask()!=masks[i])return 212;
  if(leases[4]->pTexture==leases[0]->pTexture)return 213;
  shadowMapsShare.NextCubeFrame();shadowMapsShare.TouchCubeChannel(leases[0]);
  CObj<CCubeTextureChannel> replacement=shadowMapsShare.AllocCubeChannel();
  if(!replacement || !replacement->pTexture || leases[1]->pTexture || !leases[0]->pTexture || replacement->nChannel!=1)return 214;
  NGfx::CRenderContext context;context.SetVirtualRT();context.SetRegister(0);context.ClearBuffers(0x804080c0);
  context.SetColorWrite(NGfx::COLORWRITE_ALL);context.SetStencil(NGfx::STENCIL_NONE);context.SetDepth(NGfx::DEPTH_NONE);context.SetAlphaCombine(NGfx::COMBINE_NONE);
  NGfx::CopyLightmapRegister(&context,3,0,.5f);
  // CopyRegister owns its own render state, even when its caller has disabled
  // all color writes. The old source register is read from the actual GPU.
  context.SetColorWrite(NGfx::COLORWRITE_NONE);context.Use();NGfx::CopyRegister(0,3);
  auto capture=[&](int reg){NGfx::CRenderContext screen;screen.SetScreenRT();screen.ClearBuffers(0);screen.SetColorWrite(NGfx::COLORWRITE_ALL);screen.SetStencil(NGfx::STENCIL_NONE);screen.SetDepth(NGfx::DEPTH_NONE);screen.SetAlphaCombine(NGfx::COMBINE_NONE);CTRect<float> size;NGfx::GetRegisterSize(&size);NGfx::CopyTexture(screen,NGfx::GetScreenRect(),CTRect<float>(0,0,128,128),NGfx::GetRegisterTexture(reg),size);CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);return image;};
  auto copied=capture(0);if(!Color(copied,64,64,32,64,96) || abs(int(copied[64][64].a)-64)>3)return 215;
  CObjectInfo::SData data;
  for(auto position:{CVec3(-.75f,.75f,.5f),CVec3(.75f,.75f,.5f),CVec3(.75f,-.75f,.5f),CVec3(-.75f,-.75f,.5f)}){SVertex v{};v.pos=position;v.tex=CVec2(.5f,.5f);NGfx::CalcCompactVector(&v.normal,CVec3(0,0,1));data.verts.push_back(v);}
  data.geometry.SetTriangles({STriangle(0,1,2),STriangle(0,2,3)});CObj<CObjectInfo> mesh=new CObjectInfo;mesh->AssignFast(data);CObj<SelectionMeshNode> node=new SelectionMeshNode(mesh);
  CObj<IMaterial> material=CreateMaterial(CVec3(1,1,1));CObj<CNonePart> part=new CNonePart(node,material,SFullGroupInfo());CObj<CAutomaticCombiner> parts=new CAutomaticCombiner;parts->AddPart(part);
  CObj<LowRamCombinerProbe> vertices=new LowRamCombinerProbe(parts,LT_NONE,CT_STATIC);vertices->Prepare();CObj<CIBCombiner> indices=new CIBCombiner(parts,LT_NONE,IBTT_VERTICES);
  SRenderGeometryInfo geometry;geometry.pVertices=vertices.GetPtr();geometry.pTriLists[TLT_GEOM]=indices.GetPtr();geometry.pTriLists[TLT_POSITION]=indices.GetPtr();
  CSceneFragments scene;SBound bound;mesh->CalcBound(&bound);CPartFlags flags;flags.Clear();flags.Set(0);int index=scene.AddGeometry(nullptr,&geometry,bound);scene.AddElement(index,flags,material,nullptr,nullptr);
  CTransformStack identity;identity.Init();const CVec4 surfaceDepth(0,0,0,.5f);
  auto seed=[&](int reg,DWORD color){context.SetRegister(reg);context.SetTransform(identity.Get());context.SetCulling(NGfx::CULL_NONE);context.SetStencil(NGfx::STENCIL_NONE);context.SetColorWrite(NGfx::COLORWRITE_ALL);context.SetDepth(NGfx::DEPTH_NORMAL);context.SetAlphaCombine(NGfx::COMBINE_NONE);context.ClearBuffers(color);context.SetColorWrite(NGfx::COLORWRITE_NONE);context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.SetVSConst(16,CVec4(0,0,0,1));Draw(context,Quad(-1,1,1,-1,.5f));};
  auto execute=[&](ERenderOperation operation,int reg,CRenderCmdList::UParameter p1,CRenderCmdList::UParameter p2,CRenderCmdList::UParameter p3,int mode){CRenderCmdList commands;SOpGenContext op(&commands.ops,scene.GetFragments()[1]);op.AddOperation(operation,100,mode,reg,p1,p2,p3);Execute(nullptr,&context,identity,commands,scene,SLightInfo());};
  seed(4,0xff112233);context.SetColorWrite(NGfx::COLORWRITE_ALPHA);
  // The final871 source stores depth in the combined sun pass, removing
  // the intermediate standalone STORE opcode. Exercise the same history
  // vertex encoding directly here, then its live TEST/COPY consumers below.
  context.SetDepth(NGfx::DEPTH_TESTONLY);context.SetVertexShader(vsCLTestPrevFrame);context.SetPixelShader(psDiffuse);context.Use();context.SetVSConst(16,surfaceDepth);context.SetVSConst(25,&identity.Get().forward.x,4);Draw(context,vertices->GetValue());
  auto stored=capture(4);if(!Color(stored,64,64,17,34,51) || abs(int(stored[64][64].a)-128)>4)return 216;
  context.SetRegister(3);context.SetColorWrite(NGfx::COLORWRITE_ALL);context.ClearBuffers(0xff2468ac);
  seed(2,0xff000000);context.SetColorWrite(NGfx::COLORWRITE_ALL);
  execute(RO_CL_COPY_LAST,2,&identity.Get().forward.x,float(3),CRenderCmdList::UParameter(),DPM_EQUAL);
  auto projected=capture(2);if(!Color(projected,64,64,36,104,172))return 217;
  for(int oldAlpha:{128,32,224}) {
    context.SetRegister(4);context.SetColorWrite(NGfx::COLORWRITE_ALL);context.ClearTarget((DWORD(oldAlpha)<<24)|0x112233);
    seed(0,0xff000000);context.SetColorWrite(NGfx::COLORWRITE_NONE);
    execute(RO_CL_TEST_PREV_FRAME,0,&surfaceDepth,&identity.Get().forward.x,float(4),DPM_EQUAL|STM_MARK_2);
    context.SetRegister(0);context.SetColorWrite(NGfx::COLORWRITE_ALL);context.SetDepth(NGfx::DEPTH_NONE);context.SetStencil(NGfx::STENCIL_TEST,0x40,0x40);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);context.Use();context.SetVSConst(16,CVec4(1,1,1,1));Draw(context,Quad(-1,1,1,-1,.5f));
    auto match=capture(0);const int expected=oldAlpha==128?255:0;if(!Color(match,64,64,expected,expected,expected))return 218;
  }
  const int beforeReset=NGfx::GetDeviceCreationID();
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets) || NGfx::GetDeviceCreationID()==beforeReset)return 219;
  CObj<CCubeTextureChannel> fresh=shadowMapsShare.AllocCubeChannel();if(!fresh || !fresh->pTexture || leases[0]->pTexture || replacement->pTexture)return 220;
  std::puts("Cached renderer contracts:152 real packed leases/four channels/LRU retirement, device invalidation, actual linear-register copies, native history shader store/project/test with both depth-mismatch signs passed");return 0;
}


struct PointSettingsAccess {
  using Member=void (NGScene::CPointLight::*)(NGScene::SOpGenContext&,NGScene::ERenderPath,const NGScene::SMaterialInfo&);
  friend Member PointSettingsMethod(PointSettingsAccess);
};
template<PointSettingsAccess::Member member> struct PointSettingsFriend {
  friend PointSettingsAccess::Member PointSettingsMethod(PointSettingsAccess) {return member;}
};
template struct PointSettingsFriend<&NGScene::CPointLight::Add>;

int RunRuntimeSettings() {
  const auto resolution=NGlobal::GetVar("gfx_register_resolution",1);
  const auto buffering=NGlobal::GetVar("gfx_block_buffering",0);
  const auto decals=NGlobal::GetVar("gfx_decals",1);
  struct Restore {
    NGlobal::CValue resolution,buffering,decals;
    ~Restore() {
      NGlobal::SetVar("gfx_register_resolution",resolution);
      NGlobal::SetVar("gfx_block_buffering",buffering);
      NGlobal::SetVar("gfx_decals",decals);
    }
  } restore{resolution,buffering,decals};
  NGfx::SRenderTargetsInfo targets;targets.AddTex(16,1);targets.AddCube(16,1);targets.nRegisters=1;
  targets.Clear();
  if(!targets.targets.empty() || !targets.cubeTargets.empty() || targets.nRegisters)return 190;
  targets.nRegisters=1;
  for(float area:{.5f,1.f,2.f,4.f}) {
    NGlobal::SetVar("gfx_register_resolution",area);
    if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 191;
    CTRect<float> size;NGfx::GetRegisterSize(&size);
    if(size.x2!=Float2Int(128*sqrt(area)) || size.y2!=Float2Int(128*sqrt(area)*(564.f/768.f)))return 192;
    CDynamicCast<NGfx::I2DBuffer> texture(NGfx::GetRegisterTexture(0));
    if(!texture || texture->GetXSize()!=int(size.x2) || texture->GetYSize()!=int(size.y2))return 193;
  }
  // Legacy configs contain both buffering values. Neither may turn a depth
  // clear into a color clear or force a screen readback. bgfx now bounds the
  // presentation queue directly. A no-op fails the farther green draw; a
  // color clear loses the red right half. Readback files are never created.
  for(int blocking:{0,1}) {
    NGlobal::SetVar("gfx_block_buffering",blocking);
    NGfx::CRenderContext context;context.SetScreenRT();context.SetCulling(NGfx::CULL_NONE);
    context.SetDepth(NGfx::DEPTH_NORMAL);context.SetStencil(NGfx::STENCIL_NONE);
    context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
    context.ClearBuffers(0xff000000);
    auto nearQuad=Quad(-1,1,1,-1,.2f),farQuad=Quad(-1,1,0,-1,.8f);
    context.SetVSConst(16,CVec4(1,0,0,1));Draw(context,nearQuad);
    context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,farQuad);
    CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
    if(!Color(image,32,64,255,0,0) || !Color(image,96,64,255,0,0))return 194;
    const auto readbacks=NGfx::BlockingReadbackCountForDiagnostics();
    NGScene::ClearScreenZBuffer();
    if(NGfx::BlockingReadbackCountForDiagnostics()!=readbacks)return 198;
    context.Use(); // Constants belong to the rebound context/shader.
    context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,farQuad);
    NGfx::MakeScreenShot(&image,false);
    if(!Color(image,32,64,0,255,0) || !Color(image,96,64,255,0,0))return 195;
  }
  CObj<NGScene::IGScene> scene=NGScene::CreateScene();
  NGScene::SDecalMappingInfo mapping{CVec3(0,0,0),CVec3(0,0,1),1,0};
  NGlobal::SetVar("gfx_decals",1);
  CObj<NGScene::CDecalTarget> first=scene->CreateDecalTarget(vector<CObjectBase*>(),mapping);
  if(!first)return 196;
  NGlobal::SetVar("gfx_decals",0);
  CObj<NGScene::CDecalTarget> suppressed=scene->CreateDecalTarget(vector<CObjectBase*>(),mapping);
  if(suppressed || scene->AddDecal(nullptr,nullptr))return 197;
  NGlobal::SetVar("gfx_decals",1);
  CObj<NGScene::CDecalTarget> restored=scene->CreateDecalTarget(vector<CObjectBase*>(),mapping);
  if(!restored || !first)return 198;
  // Generate the actual per-fragment point-light operations. Global specular
  // and point specular are separate controls; neither should alias the other.
  const auto specular=NGlobal::GetVar("gfx_specular",1),pointSpecular=NGlobal::GetVar("gfx_point_specular",1);
  struct RestoreSpecular {NGlobal::CValue all,point;~RestoreSpecular(){NGlobal::SetVar("gfx_specular",all);NGlobal::SetVar("gfx_point_specular",point);}} restoreSpecular{specular,pointSpecular};
  CObj<NGfx::CTexture> diffuseTexture=NGfx::MakeTexture(2,2,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> pixels(diffuseTexture,0,NGfx::INPLACE);for(int y=0;y<2;++y)for(int x=0;x<2;++x)pixels[y][x]=NGfx::SPixel8888(255,255,255,255);}
  CObj<AmbientTextureNode> diffuseNode=new AmbientTextureNode(diffuseTexture);
  CObj<NGScene::IMaterial> material=NGScene::CreateMaterial(CVec3(1,1,1),diffuseNode,nullptr,16,CVec3(1,1,1));
  const auto& info=material->GetMaterialInfo();
  if(info.diffuse.type!=NGScene::SMaterialInfo::T_TEXTURE || info.specular.type!=NGScene::SMaterialInfo::T_COLOR)return 199;
  NGScene::CSceneFragments fragments;NGScene::SRenderGeometryInfo geometry;SBound bounds;bounds.BoxInit(VNULL3,CVec3(1,1,1));
  const int index=fragments.AddGeometry(nullptr,&geometry,bounds);NGScene::CPartFlags flags;flags.Clear();flags.Set(0);
  fragments.AddElement(index,flags,material,nullptr,nullptr);
  CObj<NGScene::CPointLight> point=new NGScene::CPointLight(CVec3(1,1,1),VNULL3,4,nullptr,false,false);
  for(auto controls:{std::pair<int,int>(1,0),std::pair<int,int>(0,1),std::pair<int,int>(1,1)}) {
    NGlobal::SetVar("gfx_specular",controls.first);NGlobal::SetVar("gfx_point_specular",controls.second);
    NGScene::CRenderCmdList commands;NGScene::SOpGenContext op(&commands.ops,fragments.GetFragments()[1]);
    (point.GetPtr()->*PointSettingsMethod(PointSettingsAccess{}))(op,NGScene::RP_GF3_CL,info);
    int diffuse=0,gloss=0,halfVector=0;
    for(const auto& command:commands.ops) {
      diffuse+=command.op==NGScene::RO_PNT_LIT_TEXTURE;
      gloss+=command.op==NGScene::RO_PP_SPECULAR_COLOR_PNT;
      halfVector+=command.op==NGScene::RO_NHCALC;
      if(command.pFrag!=fragments.GetFragments()[1])return 200;
    }
    if(diffuse!=1 || gloss!=controls.second || halfVector!=controls.second)return 201;
  }
  std::puts("Runtime settings: target-list reset, four real register sizes, depth/color GPU pixels with buffering off/on, live decal suppression/restoration and independent point specular passed");
  return 0;
}

int Run() {
  NGfx::SRenderTargetsInfo targets;targets.nRegisters=1;targets.AddTex(16,1);
  if(!NGfx::SetMode(NGfx::SVideoMode(128,128,32,NGfx::WINDOWED),targets))return 3;
  NGfx::CRenderContext context;context.SetCulling(NGfx::CULL_NONE);context.SetDepth(NGfx::DEPTH_NORMAL);
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  context.ClearBuffers(0xff000000);
  auto red=Quad(-1,1,1,-1,0.5f);context.SetVSConst(16,CVec4(1,0,0,1));Draw(context,red);
  // A farther primitive must fail depth; a nearer half must replace red.
  auto farther=Quad(-1,1,1,-1,0.8f);context.SetVSConst(16,CVec4(0,1,0,1));Draw(context,farther);
  auto nearer=Quad(0,1,1,-1,0.2f);context.SetVSConst(16,CVec4(0,0,1,1));Draw(context,nearer);
  CArray2D<NGfx::SPixel8888> image;NGfx::MakeScreenShot(&image,false);
  if(image.GetXSize()!=128 || image.GetYSize()!=128 || !Color(image,32,64,255,0,0) || !Color(image,96,64,0,0,255))return 4;
  // A clear after submitted geometry must stay after it, and texture targets
  // must be usable by a later screen pass in the same frame.
  auto target=NGfx::MakeTexture(16,16,1,NGfx::SPixel8888::ID,NGfx::TARGET,NGfx::CLAMP);
  CObj<NGfx::CTexture> targetOwner=target;
  context.SetTextureRT(target);context.ClearBuffers(0xff00ff00);
  context.SetScreenRT();context.ClearBuffers(0xff000000);
  context.SetVertexShader(vsTexture);context.SetPixelShader(psTextureCopyAlpha);context.SetTexture(0,target);
  Draw(context,red);NGfx::MakeScreenShot(&image,false);
  if(!Color(image,64,64,0,255,0))return 5;
  // Regular texture subregions are copied from the CPU staging surface.
  CObj<NGfx::CTexture> texture=NGfx::MakeTexture(4,4,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  { NGfx::CTextureLock<NGfx::SPixel8888> lock(texture,0,NGfx::INPLACE);
    for(int y=0;y<4;++y)for(int x=0;x<4;++x)lock[y][x]=NGfx::SPixel8888(255,255,0,255); }
  context.ClearBuffers(0xff000000);context.SetTexture(0,texture);Draw(context,red);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,64,64,255,255,0))return 6;
  // Shadow passes share stencil bits; writing bit 0x40 must preserve 0x80.
  context.SetVertexShader(vsConstLight);context.SetPixelShader(psDiffuse);
  context.SetDepth(NGfx::DEPTH_NONE);context.ClearBuffers(0xff000000);
  auto leftHalf=Quad(-1,1,0,-1,0.5f);
  context.SetColorWrite(NGfx::COLORWRITE_NONE);context.SetStencil(NGfx::STENCIL_WRITE,0x80,0x80);
  Draw(context,leftHalf);
  context.SetStencil(NGfx::STENCIL_WRITE,0x40,0x40);Draw(context,red);
  context.SetStencil(NGfx::STENCIL_TEST,0x80,0x80);context.SetColorWrite(NGfx::COLORWRITE_ALL);
  context.SetVSConst(16,CVec4(0,0,1,1));Draw(context,red);
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,0,0,255) || !Color(image,96,64,0,0,0))return 11;
  context.SetStencil(NGfx::STENCIL_NONE);context.ClearBuffers(0xffff0000);
  context.SetAlphaCombine(NGfx::COMBINE_ALPHA);context.SetVSConst(16,CVec4(0,1,0,0.5f));Draw(context,red);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,64,64,128,128,0))return 12;
  context.SetAlphaCombine(NGfx::COMBINE_NONE);context.ClearBuffers(0xff000000);
  NGfx::pDevice->SetRenderState(D3DRS_ALPHATESTENABLE,TRUE);
  NGfx::pDevice->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_GREATER);
  NGfx::pDevice->SetRenderState(D3DRS_ALPHAREF,128);
  context.SetVSConst(16,CVec4(1,0,0,0.25f));Draw(context,red);
  context.SetVSConst(16,CVec4(0,1,0,0.75f));Draw(context,nearer);
  NGfx::MakeScreenShot(&image,false);
  if(!Color(image,32,64,0,0,0) || !Color(image,96,64,0,255,0))return 13;
  NGfx::pDevice->SetRenderState(D3DRS_ALPHATESTENABLE,FALSE);
  // The same pixel shader must select its cube-sampler variant at runtime.
  CObj<NGfx::CCubeTexture> cube=NGfx::MakeCubeTexture(4,1,NGfx::SPixel8888::ID,NGfx::REGULAR);
  for(int face=0;face<6;++face) {
    NGfx::CTextureLock<NGfx::SPixel8888> lock(cube,NGfx::EFace(face),0,NGfx::INPLACE);
    for(int y=0;y<4;++y)for(int x=0;x<4;++x)lock[y][x]=NGfx::SPixel8888(0,255,255,255);
  }
  context.ClearBuffers(0xff000000);context.SetVertexShader(vsRenderCubeMap);
  context.SetPixelShader(psTextureCopyAlpha);context.SetTexture(0,cube);Draw(context,red);
  NGfx::MakeScreenShot(&image,false);if(!Color(image,64,64,0,255,255))return 14;
  // Existing UI transforms subtract half a pixel. Linear filtering must still
  // map a 128x128 texture to 128x128 pixels without mixing adjacent texels.
  CObj<NGfx::CTexture> checker=NGfx::MakeTexture(128,128,1,NGfx::SPixel8888::ID,NGfx::REGULAR,NGfx::CLAMP);
  {NGfx::CTextureLock<NGfx::SPixel8888> lock(checker,0,NGfx::INPLACE);
    for(int y=0;y<128;++y)for(int x=0;x<128;++x)lock[y][x]=(x+y)&1 ? NGfx::SPixel8888(0,0,255,255) : NGfx::SPixel8888(255,0,0,255);}
  auto pixelsQuad=Quad(-1-1.0f/128,1+1.0f/128,1-1.0f/128,-1+1.0f/128,0.5f);
  context.ClearBuffers(0xff000000);context.SetVertexShader(vsTexture);context.SetTexture(0,checker);Draw(context,pixelsQuad);
  NGfx::MakeScreenShot(&image,false);
  for(int y=32;y<36;++y)for(int x=32;x<36;++x)
    if(!Color(image,x,y,(x+y)&1?0:255,0,(x+y)&1?255:0))return 15;
  NGfx::Flip();
  NGfx::BgfxTexture* invalid=nullptr;
  if(NGfx::pDevice->CreateTexture(0,4,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&invalid,nullptr)!=E_INVALIDARG || invalid)return 7;
  if(!NGfx::SetMode(NGfx::SVideoMode(256,128,32,NGfx::WINDOWED),targets))return 8;
  context.SetScreenRT();context.ClearBuffers(0xffff00ff);NGfx::MakeScreenShot(&image,false);
  if(image.GetXSize()!=256 || image.GetYSize()!=128 || !Color(image,128,64,255,0,255))return 9;
  return NGfx::pDevice->Healthy()?0:10;
}
}
int main(int argc,char** argv) {
  S2Platform::SetErrorDialogs(false);
  if(!S2Platform::Init("Silent Storm bgfx regression",128,128,true))return 1;
  if(!NGfx::Init3D(static_cast<HWND>(S2Platform::NativeWindow()))) {S2Platform::Done();return 2;}
  int result=argc>1 && std::string(argv[1])=="--occlusion-queries" ? RunOcclusionQueries() :
             argc>1 && std::string(argv[1])=="--occlusion-scene" ? RunOcclusionScene() :
             argc>1 && std::string(argv[1])=="--alpha-add" ? RunAlphaAdd() :
             argc>2 && std::string(argv[1])=="--terrain-hd" ? RunTerrainHD(argv[2]) :
             argc>1 && std::string(argv[1])=="--focus-restore" ? RunFocusRestore() :
             argc>1 && std::string(argv[1])=="--display" ? RunDisplay() :
             argc>1 && std::string(argv[1])=="--geometry" ? RunGeometry() :
             argc>1 && std::string(argv[1])=="--partial" ? RunPartialGeometry() :
             argc>1 && std::string(argv[1])=="--index-ring" ? RunIndexRing() :
             argc>1 && std::string(argv[1])=="--passes" ? RunPassStress() :
             argc>1 && std::string(argv[1])=="--graphics" ? RunGraphicsOptions() :
             argc>1 && std::string(argv[1])=="--runtime-settings" ? RunRuntimeSettings() :
             argc>1 && std::string(argv[1])=="--cached-renderer-contracts" ? RunCachedRendererContracts() :
             argc>1 && std::string(argv[1])=="--packed-point-channels" ? RunPackedPointChannels() :
             argc>1 && std::string(argv[1])=="--shadow-pcf" ? RunShadowPcf() :
             argc>1 && std::string(argv[1])=="--specular-projection" ? RunSpecularProjection() :
             argc>1 && std::string(argv[1])=="--cached-point-shadow" ? RunCachedPointLighting(false,true) :
             argc>1 && std::string(argv[1])=="--cached-point-bump" ? RunCachedPointLighting(true) :
             argc>1 && std::string(argv[1])=="--cached-point-lighting" ? RunCachedPointLighting() :
             argc>1 && std::string(argv[1])=="--lit-surface-alpha" ? RunLitSurfaceAlpha() :
             argc>1 && std::string(argv[1])=="--ambient-decal-texture" ? RunAmbientDecalTexture() :
             argc>1 && std::string(argv[1])=="--resource-cleanup" ? RunResourceCleanup() :
             argc>1 && std::string(argv[1])=="--cube-filtering" ? RunCubeTextureFiltering() :
             argc>1 && std::string(argv[1])=="--render-param-alias" ? RunRenderParameterAlias() :
             argc>1 && std::string(argv[1])=="--render-param-order" ? RunRenderParameterOrder() :
             argc>1 && std::string(argv[1])=="--low-ram-combiner" ? RunLowRamCombiner() :
             argc>1 && std::string(argv[1])=="--released-texture-copy" ? RunReleasedTextureCopy() :
             argc>1 && std::string(argv[1])=="--stationary-fog" ? RunStationaryFog() :
             argc>1 && std::string(argv[1])=="--selection-stencil" ? RunSelectionStencil() : Run();
  NGfx::Done3D();S2Platform::Done();
  if(result)fprintf(stderr,"bgfx regression failure code=%d\n",result);
  if(!result)fprintf(stdout,"bgfx shaders, depth, pass order, render targets, texture upload, stencil masks, blending, alpha test, cube sampling, readback, resize and shutdown passed\n");
  return result;
}
