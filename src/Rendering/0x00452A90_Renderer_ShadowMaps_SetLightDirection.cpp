#include <math.h>
#include <xmmintrin.h>
namespace Math { class __declspec(align(16)) Matrix4x4f { public: Matrix4x4f& operator=(const float*); float v0,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11,v12,v13,v14,v15; }; }
struct __declspec(align(16)) Vector3 { float x,y,z,w; static Vector3* Normalized(Vector3*, const Vector3*); };
struct FloatBlock16 { float v0,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11,v12,v13,v14,v15; };
namespace Renderer { class ShadowMaps { public: static void __cdecl SetLightDirection(float*); static Vector3 s_lightDirection; static Math::Matrix4x4f s_lightViewMatrix; }; }
// FUNCTION: 0x00452A90
void __cdecl Renderer::ShadowMaps::SetLightDirection(float* direction) {
 static volatile float s_lightAngleLimit;
 Vector3 out, in;
 in.x=direction[0]; in.y=direction[1]; in.z=direction[2];
 Vector3* n=Vector3::Normalized(&out,&in);
 float limit=s_lightAngleLimit;
 *(__m128*)&s_lightDirection=*(__m128*)n;
 float angle=(float)acos((double)s_lightDirection.z);
 if (angle > limit) {
  s_lightDirection.z=-(float)cos((double)limit);
  n=Vector3::Normalized(&out,&s_lightDirection);
  *(__m128*)&s_lightDirection=*(__m128*)n;
 }
 Vector3 d; d.x=s_lightDirection.x; d.y=s_lightDirection.y; d.z=s_lightDirection.z;
 out.x=d.z*0.0f-d.y*0.0f; out.y=d.x*0.0f-d.z; out.z=d.y-d.x*0.0f;
 Vector3::Normalized(&in,&out);
 out.x=in.z*d.y-in.y*d.z; out.y=in.x*d.z-d.x*in.z; out.z=d.x*in.y-in.x*d.y;
 Vector3 r; n=Vector3::Normalized(&r,&out);
 *(__m128*)&out=*(__m128*)n;
 FloatBlock16 mat;
 mat.v0=out.x; mat.v1=out.y; mat.v2=out.z; mat.v3=0.0f;
 mat.v4=in.x; mat.v5=in.y; mat.v6=in.z; mat.v7=0.0f;
 mat.v8=-d.x; mat.v9=-d.y; mat.v10=-d.z; mat.v11=0.0f;
 mat.v12=0.0f; mat.v13=0.0f; mat.v14=0.0f; mat.v15=1.0f;
 Math::Matrix4x4f tmp;
 Math::Matrix4x4f& m=(tmp=(const float*)&mat);
 *(__m128*)&s_lightViewMatrix.v0=*(__m128*)&m.v0;
 *(__m128*)&s_lightViewMatrix.v4=*(__m128*)&m.v4;
 *(__m128*)&s_lightViewMatrix.v8=*(__m128*)&m.v8;
 *(__m128*)&s_lightViewMatrix.v12=*(__m128*)&m.v12;
}
