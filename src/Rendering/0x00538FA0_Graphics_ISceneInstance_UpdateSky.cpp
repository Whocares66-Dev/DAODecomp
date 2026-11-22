#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
#include "Renderer/ICameraInternal.h"
#include <string.h>
extern float g_preethamAirRefractiveIndex, g_preethamMolecularDensity;
extern float DAT_00AF7830;
struct Color4 { float x,y,z,w; };
struct Color3 { float x,y,z; };
__forceinline void SetScalar(AtmosphereConstants* sky, int offset, float v) { *(float*)((char*)sky+offset)=v; }
__forceinline void SetSun(AtmosphereConstants* sky,const Color4& c) { sky->m28=c.x; sky->m2c=c.y; sky->m30=c.z; }
__forceinline void SetCloud(AtmosphereConstants* sky,const Color4& c) { sky->m68=c.x; sky->m6c=c.y; sky->m70=c.z; }
__forceinline void SetColor(float* dst, const Color4& src) { dst[0]=src.x; dst[1]=src.y; dst[2]=src.z; }
extern Color4 g_fogOverrideColor;
extern float g_fogOverrideIntensity, g_fogOverrideCap, g_fogOverrideZenith;
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 int proxy; T* first; T* last; T* end;
 T* data() {
  T* p=first;
  unsigned n = p == 0 ? 0 : last-p;
  if (n > 0) {
   if (p > last) _invalid_parameter_noinfo();
   if (p >= last) _invalid_parameter_noinfo();
   return p;
  }
  return 0;
 }
 bool empty() const { return (first == 0 ? 0 : last-first) == 0; }
 T& operator[](unsigned i) {
  T* p=first+i;
  if (p > last) _invalid_parameter_noinfo();
  if (p >= last) _invalid_parameter_noinfo();
  return *p;
 }
};
}
class AtmosphereSky { public: void Recompute(void*,float,float,float,float); void SetDefaults(int); };
struct SkyMatrix { int data[16]; };
namespace Renderer { void* __cdecl ResolveCamera(void*); }
namespace Graphics {
extern bool g_fogOverrideEnabled;
class ISceneInstance { public:
 int pad0[5];
 std::vector<Math::Vector4f> fogParameters;
 float waterFogParameters, unk28; int pad2c[2];
 std::vector<Math::Vector4f> skyParameters;
 std::vector<Math::Vector4f> cloudParameters;
 int pad54[4]; void* layout; int pad68[8]; AtmosphereConstants* atmosphere;
 void* GetCamera();
 void UpdateSky();
};
}
// FUNCTION: 0x00538FA0
void Graphics::ISceneInstance::UpdateSky() {
 static unsigned char s_skyHold, s_skyHoldCapture;
 static float s_savedSunIntensity;
 static float s_savedTurbidity;
 static float s_savedEarthReflectance;
 static float s_savedMieMultiplier;
 static float s_savedRayleighMultiplier;
 static float s_savedDistanceMultiplier;
 static float s_savedAtmosphereAlpha;
 static float s_savedCloudDensity;
 static float s_savedCloudSharpness;
 static float s_savedCloudDepth;
 static float s_savedCloudRangeMultiplier1;
 static float s_savedCloudRangeMultiplier2;
 static float s_savedFogIntensity;
 static float s_savedFogCap;
 static float s_savedFogZenith;
 static float s_savedBlock0x18;
 static float s_savedMoonScale;
 static float s_savedMoonAlpha;
 static float s_savedBlock0x80;
 static float s_savedDiscAngle;
 static Color4 s_savedSunColor, s_savedCloudColor, s_savedFogColor;
 void* owner = layout;
 if (owner) {
  AtmosphereConstants* sky = (AtmosphereConstants*)((char*)owner+0x120);
  Renderer::ICameraInternal* camera = (Renderer::ICameraInternal*)Renderer::ResolveCamera(GetCamera());
  ((AtmosphereSky*)sky)->Recompute(owner,camera->GetFloat13C(),g_preethamAirRefractiveIndex,g_preethamMolecularDensity,DAT_00AF7830);
  *atmosphere = (void*)sky;
 } else { ((AtmosphereSky*)atmosphere)->SetDefaults(2); }
 if (g_fogOverrideEnabled) {
  atmosphere->m10=(volatile float&)g_fogOverrideCap;
  atmosphere->m0c=g_fogOverrideIntensity;
  atmosphere->m14=g_fogOverrideZenith;
  AtmosphereConstants* fogSky=atmosphere;
  SetColor(&fogSky->m00,g_fogOverrideColor);
  (volatile int&)fogSky->unk84=1;
  ((AtmosphereSky*)atmosphere)->Recompute(owner,0.0f,g_preethamAirRefractiveIndex,g_preethamMolecularDensity,DAT_00AF7830);
 }
 if (s_skyHold == 1) {
  if (s_skyHoldCapture == 1) {
   { __declspec(align(16)) Color4 temp;
    temp.x=atmosphere->m28; temp.y=atmosphere->m2c; temp.z=atmosphere->m30; temp.w=1.0f;
    s_savedSunColor=temp;
   }
   { __declspec(align(16)) Color4 temp;
    temp.x=atmosphere->m68; temp.y=atmosphere->m6c; temp.z=atmosphere->m70; temp.w=1.0f;
    s_savedCloudColor=temp;
   }
   s_savedSunIntensity=atmosphere->m34;
   s_savedTurbidity=atmosphere->m38;
   s_savedEarthReflectance=atmosphere->m3c;
   s_savedMieMultiplier=atmosphere->m40;
   s_savedRayleighMultiplier=atmosphere->m44;
   s_savedDistanceMultiplier=atmosphere->m48;
   s_savedAtmosphereAlpha=atmosphere->m4c;
   s_savedCloudDensity=atmosphere->m54;
   s_savedCloudSharpness=atmosphere->m58;
   s_savedCloudDepth=atmosphere->m5c;
   s_savedCloudRangeMultiplier1=atmosphere->m60;
   s_savedCloudRangeMultiplier2=atmosphere->m64;
   s_savedFogIntensity=atmosphere->m0c;
   s_savedFogCap=atmosphere->m10;
   s_savedFogZenith=atmosphere->m14;
   s_savedBlock0x18=atmosphere->m18;
   { __declspec(align(16)) Color4 temp;
    temp.x=atmosphere->m00; temp.y=atmosphere->m04; temp.z=atmosphere->m08; temp.w=1.0f;
    s_savedFogColor=temp;
   }
   s_savedMoonScale=atmosphere->m74;
   s_savedMoonAlpha=atmosphere->m78;
   s_savedBlock0x80=atmosphere->m80;
   double discAngle=atmosphere->m7c;
   (volatile unsigned char&)s_skyHoldCapture=0;
   s_savedDiscAngle=(float)discAngle;
  } else {
   AtmosphereConstants* sunSky=atmosphere;
   SetSun(sunSky,s_savedSunColor);
   sunSky->m34=s_savedSunIntensity;
   atmosphere->m38=s_savedTurbidity;
   atmosphere->m3c=s_savedEarthReflectance;
   atmosphere->m40=s_savedMieMultiplier;
   atmosphere->m44=s_savedRayleighMultiplier;
   atmosphere->m48=s_savedDistanceMultiplier;
   atmosphere->m4c=s_savedAtmosphereAlpha;
   atmosphere->m54=s_savedCloudDensity;
   atmosphere->m58=s_savedCloudSharpness;
   atmosphere->m5c=s_savedCloudDepth;
   atmosphere->m60=s_savedCloudRangeMultiplier1;
   atmosphere->m64=s_savedCloudRangeMultiplier2;
   AtmosphereConstants* cloudSky=atmosphere;
   SetCloud(cloudSky,s_savedCloudColor);
   SetColor(&cloudSky->m00,s_savedFogColor);
   cloudSky->m0c=s_savedFogIntensity;
   atmosphere->m10=s_savedFogCap;
   atmosphere->m18=s_savedBlock0x18;
   atmosphere->m14=s_savedFogZenith;
   atmosphere->m74=s_savedMoonScale;
   atmosphere->m78=s_savedMoonAlpha;
   atmosphere->m80=s_savedBlock0x80;
   atmosphere->m7c=s_savedDiscAngle;
   atmosphere->unk84=1;
  }
  ((AtmosphereSky*)atmosphere)->Recompute(owner,0.0f,g_preethamAirRefractiveIndex,g_preethamMolecularDensity,DAT_00AF7830);
 }
 Math::Vector4f* fog = fogParameters.data();
 Math::Vector4f* sky = skyParameters.data();
 Math::Vector4f* cloud = cloudParameters.data();
 ((Math::VectorUA4f*)(sky+0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->v90);
 ((Math::VectorUA4f*)(sky+1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->va0);
 ((Math::VectorUA4f*)(sky+2))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->vb0);
 ((Math::VectorUA4f*)(sky+3))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->vc0);
 ((Math::VectorUA4f*)(sky+4))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->v110);
 *(SkyMatrix*)(sky+5) = *(SkyMatrix*)&atmosphere->v120;
 ((Math::VectorUA4f*)(cloud+0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->vd0);
 ((Math::VectorUA4f*)(cloud+1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->ve0);
 ((Math::VectorUA4f*)(cloud+2))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->v160);
 waterFogParameters=atmosphere->v110.z; unk28=atmosphere->v110.w;
 ((Math::VectorUA4f*)(fog+0))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->vf0);
 ((Math::VectorUA4f*)(fog+1))->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&atmosphere->v100);
}



