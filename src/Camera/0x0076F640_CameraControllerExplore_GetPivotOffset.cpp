#include <xmmintrin.h>
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class CameraControllerBase { public: float* GetPivotOffset(float* out); float Zoom(); };
class CameraControllerExplore : public CameraControllerBase {
public:
 float GetViewBlend(int towardTactical); void* GetPivotOffset(void* out); static float s_closeViewZoom;
 char pad0[0x19c]; float heightRampCurrent; char pad1[0xc]; unsigned char heightRampActive;
};
// FUNCTION: 0x0076F640
void* CameraControllerExplore::GetPivotOffset(void* out) {
 float* __restrict o = (float*)out;
 o[0]=0.0f; o[1]=0.0f; o[2]=0.0f;
 Math::Vector4f v;
 if (heightRampActive != 0) {
  v.x=0.0f; v.y=0.0f; v.z=heightRampCurrent;
  *(__m128*)o=*(__m128*)&v;
 } else {
  float* p=CameraControllerBase::GetPivotOffset((float*)&v);
  *(__m128*)o=*(__m128*)p;
 }
 float zoom=CameraControllerBase::Zoom();
 if (zoom < s_closeViewZoom) {
  static float s_tacticalPivotHeight;
  float blend=GetViewBlend(true);
  o[2]=(1.0f-blend)*o[2]+s_tacticalPivotHeight*blend;
 }
 return out;
}


