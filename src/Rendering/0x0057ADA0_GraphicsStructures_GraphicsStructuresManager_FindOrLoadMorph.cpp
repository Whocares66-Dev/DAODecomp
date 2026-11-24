#include <Multithreading/ScopedLock.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace GraphicsStructures { class Morph; }
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
namespace std { template<> void vector<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Morph>&); }
namespace GraphicsStructures {
class Morph { public: char pad0[8]; ECBase::ECString name; };
typedef Multithreading::SynchSafePointer<Morph> Ptr;
Ptr LoadMorph(void*, void*);
class GraphicsStructuresManager { public:
 char pad0[0x48]; ECBase::ECDynArray<Ptr> list48; char pad58[0x30]; int mutex88;
 Ptr FindOrLoadMorph(void*, void*);
}; }
// FUNCTION: 0x0057ADA0
GraphicsStructures::Ptr GraphicsStructures::GraphicsStructuresManager::FindOrLoadMorph(void* name, void* device) {
 Ptr result((void*)0);
 {
  Multithreading::ScopedLock lock(&mutex88, false);
  lock.Lock(-1);
  unsigned count = list48.size();
  for (unsigned i=0; i<count; ++i) {
   if (list48.GetOrDefault(i)->target) {
    ECBase::ECString* str = (ECBase::ECString*)((char*)list48.GetOrDefault(i)->Get() + 8);
    if (str->EqualsNoCase((ECBase::ECString*)name)) {
    ((ResourceHandle&)result) = (ResourceHandle&)*list48.GetOrDefault(i);
    result.MakeStrong();
    return result;
   }
   }
  }
 }
 ((ResourceHandle&)result) = (ResourceHandle&)LoadMorph(name, device);
 if (result.target) {
  Multithreading::ScopedLock lock(&mutex88, false);
  lock.Lock(-1);
  list48.push_back(result);
  list48.Back().MakeWeak();
 }
 return result;
}



