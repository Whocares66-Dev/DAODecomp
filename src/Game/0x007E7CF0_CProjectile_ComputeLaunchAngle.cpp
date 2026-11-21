#include <math.h>
#include <xmmintrin.h>
namespace Math { __declspec(align(16)) struct Vector4f { float x,y,z,w; }; }
struct CProjectile {
 char pad0[0x120]; float unk120, unk124, unk128; char pad1[0x460-0x12c]; float mass, initialSpeed; char pad2[0x4b9-0x468]; bool wideAngle;
 Math::Vector4f* GetDestination(Math::Vector4f*); void MarkForRemoval(); float ComputeLaunchAngle();
};
// FUNCTION: 0x007E7CF0
float CProjectile::ComputeLaunchAngle() {
 static const double s_gravity = -9.8100004196167;
 float angle = 0.0f;
 float h, dist;
 { Math::Vector4f dest, src;
 src.x = unk120; src.y = unk124; src.z = unk128;
 GetDestination(&dest);
 h = dest.z - src.z;
 dest.z = src.z = 0.0f;
 *(__m128*)&src = _mm_sub_ps(*(__m128*)&dest, *(__m128*)&src);
 float len = src.y*src.y + src.x*src.x + src.z*src.z;
 dist = sqrtf(len);
 }
 if (dist > 1e-6f) {
  float v = initialSpeed;
  float g = (float)(mass * s_gravity);
  double t = dist * g;
  float v4 = (float)pow((double)v, 4.0);
  float disc = v4 - (dist * t - (2.0*h)*v*v)*g;
  if (disc > 0.0f) {
   float s = sqrtf(disc);
   double v2 = v*v;
   float a = (float)fabs(atan((float)((v2+s)/t)));
   float b = (float)fabs(atan((float)((v2-s)/t)));
   angle = !wideAngle ? (a < b ? a : b) : (a > b ? a : b);
  } else MarkForRemoval();
 }
 return (float)(angle * 57.29582595825195);
}









