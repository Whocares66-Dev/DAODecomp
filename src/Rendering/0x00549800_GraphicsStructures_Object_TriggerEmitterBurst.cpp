#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace ECBase { template<class T> class ECDynArray { public: std::vector<T> values; __forceinline T* begin() { return !values.empty() ? &values.front() : 0; } __forceinline T* end() { return !values.empty() ? &values.back() + 1 : 0; } }; }
namespace GraphicsStructures {
class ObjectNodeEmitter { public:
 virtual ~ObjectNodeEmitter(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual ECBase::ECString* GetName();
 int pad0[0x40c/4]; bool flag410; int field414;
};

class Object { public: void TriggerEmitterBurst(const wchar_t*); int pad0[0x98/4]; ECBase::ECDynArray<ObjectNodeEmitter*> emitters; };
}
// FUNCTION: 0x00549800
void GraphicsStructures::Object::TriggerEmitterBurst(const wchar_t* name) {
 if (!*name) {
  for (ObjectNodeEmitter** i = emitters.begin(); i != emitters.end(); ++i)
   if ((*i)->field414 == 1) (*i)->flag410 = true;
 } else {
  for (ObjectNodeEmitter** i = emitters.begin(); i != emitters.end(); ++i)
   if ((*i)->field414 == 1 && (*i)->GetName()->EqualsNoCase(name) == 1) (*i)->flag410 = true;
 }
}




