#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace ScriptVariableNames { class Entry; }
namespace Multithreading {

class ScopedLock { public: int pad[2]; ScopedLock(void*, bool); ~ScopedLock(); bool Lock(int); bool Unlock(); };
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray { public: void* At(unsigned int); }; }
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end_;
 static T s_default;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T& Get(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
 T& At(unsigned int i);
};
}
class NameEntryPool {
public:
 char pad0[0x10]; std::vector<ScriptVariableNames::Entry*> slots; unsigned int inUse; Multithreading::Mutex mutex;
 bool Grow(unsigned int); void* Allocate();
};
// FUNCTION: 0x004E8110
void* NameEntryPool::Allocate() {
 ScriptVariableNames::Entry* result = 0;
 Multithreading::ScopedLock lock(&mutex, false);
 if (lock.Lock(-1)) {
  unsigned int count = slots.size();
  unsigned int idx = inUse;
  if (idx < count) { inUse = idx + 1; result = slots.Get(idx); }
  else { if (count <= 1) count = 1; if (Grow(count)) { idx = inUse; inUse = idx + 1; result = *(ScriptVariableNames::Entry**)((ECBase::ECDynArray<ScriptVariableNames::Entry*>*)&slots)->At(idx); } }
  lock.Unlock();
 }
 return result;
}

