#include <Multithreading/ScopedLock.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace GraphicsStructures { class Morph; }
namespace Multithreading {
template<class T> class SynchSafePointer { public:
 SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); }
 void Release(); void MakeWeak(); void CommitReference(); T* GetDword_0x0();
 T* target; int unk4;
}; }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { template<> void vector<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Morph>&); }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public: static T s_default;
 __forceinline unsigned size() { return this->_Myfirst == 0 ? 0 : this->_Mylast-this->_Myfirst; }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return this->_Myfirst[i]; }
 __forceinline T* at(unsigned i) { if (this->_Myfirst == 0 || i >= size()) return &s_default; return &(*this)[i]; }

}; }
namespace Core { template<class T> class VectorHelper { public: T* VectorBackOrDefault(); }; }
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
   if (list48.at(i)->target) {
    ECBase::ECString* str = (ECBase::ECString*)((char*)list48.at(i)->GetDword_0x0() + 8);
    if (str->EqualsNoCase((ECBase::ECString*)name)) {
    ((ResourceHandle&)result) = (ResourceHandle&)*list48.at(i);
    result.CommitReference();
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
  ((Core::VectorHelper<Ptr>*)&list48)->VectorBackOrDefault()->MakeWeak();
 }
 return result;
}



