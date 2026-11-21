#include <math.h>
#include <xmmintrin.h>
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class CameraRigBehaviour {
public:
 int pad0[4]; Math::Vector4f targetOrOffset, startOrFocus;
 int pad1[20]; float blendProgress, blendDuration;
 int pad2[2]; int easeOrObject;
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
 int pad0[28]; Math::Vector4f finalPosition;
 int pad1[32]; ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
 unsigned AddBehaviour(int kind,int key);
 void SetPosition(const Math::Vector4f* p,float seconds,int easeKind);
};
// FUNCTION: 0x006C45F0
void CameraRig::SetPosition(const Math::Vector4f* p,float seconds,int easeKind) {
 Math::Vector4f diff;
 *(__m128*)&diff = _mm_sub_ps(*(const __m128*)p,*(__m128*)&finalPosition);
 Math::Vector4f pos; *(__m128*)&pos = *(const __m128*)p;
 if (seconds == 0.0f || sqrtf((diff.x*diff.x+diff.y*diff.y)+diff.z*diff.z) < 1e-6f) {
  *(__m128*)&finalPosition = *(__m128*)&pos;
  return;
 }
 unsigned i = AddBehaviour(0,0);
 behaviours.At(i)->blendProgress = 0.0f;
 behaviours.At(i)->blendDuration = seconds;
 *(__m128*)&behaviours.At(i)->targetOrOffset = *(const __m128*)p;
 *(__m128*)&behaviours.At(i)->startOrFocus = *(__m128*)&finalPosition;
 behaviours.At(i)->easeOrObject = easeKind;
}

