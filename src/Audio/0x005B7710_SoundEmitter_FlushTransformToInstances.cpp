#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; }
class SoundEventInstance { public: void Set3DPosition(void*); void Set3DOrientation(void*); void Set3DVelocity(void*); };
class SoundEmitter { public:
 void FlushTransformToInstances();
 int pad0[7]; unsigned char registered, dirty; short unk1E;
 ECBase::ECDynArray<SoundEventInstance*> instances;
 Math::Vector4f position, direction, velocity;
};
// FUNCTION: 0x005B7710
void SoundEmitter::FlushTransformToInstances() {
 unsigned count = instances.size();
 for (unsigned i=0; i<count; ++i) {
  SoundEventInstance* inst = (*instances.GetOrDefault(i));
  if (inst && dirty) {
   inst->Set3DPosition(&position);
   inst->Set3DOrientation(&direction);
   inst->Set3DVelocity(&velocity);
  }
 }
 dirty = 0;
}
