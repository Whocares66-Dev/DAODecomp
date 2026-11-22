#include <xmmintrin.h>
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class CameraRigBehaviour {
public:
 int pad0[4];
 Math::Vector4f targetOrOffset, startOrFocus, farYawPitch, closeVec, focus;
 int pad1[8];
 float blendProgress, blendDuration, fromValue, toScalar;
 unsigned int easeKind;
};
extern CameraRigBehaviour* DAT_00c33ae4;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; T* end;
 unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& operator[](unsigned i) {
  if (!(i < Size())) _invalid_parameter_noinfo();
  return first[i];
 }
 T& At(unsigned i) {
  if (i < Size()) return (*this)[i];
  return DAT_00c33ae4;
 }
};
}
class CameraRig {
public:
 int pad0[6];
 float measuredYaw, yaw, measuredPitch, zoom;
 int pad1[9];
 float orbitFarRadius, pitchKept;
 int pad2[20];
 unsigned orbitObjectId;
 int pad3[22];
 ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
 void RemoveBehaviour(int kind,int key);
 unsigned AddBehaviour(int kind,int key);
 void StartOrbit(unsigned id, Math::Vector4f* p, float closeRadius, float farRadius, float closePitch, Math::Vector4f* focus);
};
// FUNCTION: 0x006C4790
void CameraRig::StartOrbit(unsigned id, Math::Vector4f* p, float closeRadius, float farRadius, float closePitch, Math::Vector4f* focus) {
 orbitObjectId = id;
 if (id == 0xffffffff && focus == 0) { RemoveBehaviour(2,0); return; }
 unsigned idx = AddBehaviour(2,0);
 behaviours.At(idx)->easeKind = id;
 Math::Vector4f a;
 a.x = farRadius; a.y = measuredYaw; a.z = measuredPitch;
 *(__m128*)&behaviours.At(idx)->targetOrOffset = *(__m128*)p;
 Math::Vector4f z;
 z.x = 0.0f; z.y = 0.0f; z.z = 0.0f;
 *(__m128*)&behaviours.At(idx)->startOrFocus = *(__m128*)&z;
 *(__m128*)&behaviours.At(idx)->farYawPitch = *(__m128*)&a;
 behaviours.At(idx)->blendProgress = 0.0f;
 behaviours.At(idx)->blendDuration = 0.0f;
 behaviours.At(idx)->fromValue = zoom;
 behaviours.At(idx)->toScalar = 0.0f;
 Math::Vector4f c;
 c.x = closeRadius; c.y = 0.0f; c.z = closePitch;
 *(__m128*)&behaviours.At(idx)->closeVec = *(__m128*)&c;
 if (focus != 0) *(__m128*)&behaviours.At(idx)->focus = *(__m128*)focus;
 orbitFarRadius = farRadius;
 pitchKept = measuredPitch;
 yaw = measuredYaw;
}
