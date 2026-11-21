#include <xmmintrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class SoundEventInstance { public: void Set3DPosition(void*); void Set3DOrientation(void*); void Set3DVelocity(void*); };
namespace std {
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 static T s_default;
 __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
 __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; }
};
}
class SoundEmitter { public:
 void FlushTransformToInstances();
 int pad0[7]; unsigned char registered, dirty; short unk1E;
 std::vector<SoundEventInstance*> instances;
 Math::Vector4f position, direction, velocity;
};
// FUNCTION: 0x005B7710
void SoundEmitter::FlushTransformToInstances() {
 unsigned count = instances.size();
 for (unsigned i=0; i<count; ++i) {
  SoundEventInstance* inst = instances[i];
  if (inst && dirty) {
   inst->Set3DPosition(&position);
   inst->Set3DOrientation(&direction);
   inst->Set3DVelocity(&velocity);
  }
 }
 dirty = 0;
}
