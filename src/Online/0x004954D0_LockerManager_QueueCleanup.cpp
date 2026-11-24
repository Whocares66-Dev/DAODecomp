#include "ECBase/ECString.h"
#include "Multithreading/ScopedLock.h"
void operator delete(void*) throw();
namespace std {


template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end;
 void push_back(const T&);
};
}
namespace ECBase {

template<class T> class ECDynArray : public std::vector<T> {
public:
 void Clear(bool);
 bool VectorContains(const T*);
};
}
#include "Stub.h"
namespace DirtySDK {
class LockerApi;
void* LockerApiGetDirectory(LockerApi*);
void LockerApiSortDirectory(LockerApi*, int, int);
}
struct LockerRef { DirtySDK::LockerApi* api; };
struct LockerEntry { char name[0x150]; char id[0x38]; int status; int rest[2]; };
struct LockerDirectory { char pad[0x60]; int count; char pad64[0xc]; LockerEntry entries[1]; };
class LockerManager {
public:
 char pad0[0x2984];
 Multithreading::Mutex mutex2984;
 ECBase::ECDynArray<unsigned int> list29a4;
 bool flag29b4;
 int QueueCleanup(LockerRef* locker);
};
// FUNCTION: 0x004954D0
int LockerManager::QueueCleanup(LockerRef* locker) {
 LockerDirectory* dir = locker && locker->api ? (LockerDirectory*)DirtySDK::LockerApiGetDirectory(locker->api) : 0;
 struct { int i; LockerEntry* entry; ECBase::ECDynArray<unsigned int>* list; Multithreading::Mutex* mutex; } state;
 int result = 0;
 state.mutex = &mutex2984;
 {
  Multithreading::ScopedLock lock(state.mutex, true);
  state.list = &list29a4;
  state.list->Clear(result);
 }
 if (dir && flag29b4 == true) {
  ECBase::ECString message;
  ECBase::ECString name;
  ECBase::ECString other;
  DirtySDK::LockerApiSortDirectory(locker->api, 4, -1);
  ECBase::ECString dirname;
  dirname.AssignUtf8((const char*)dir);
  ECBase::ECString::Format(&message, (unsigned short*)L"QueueLockerCleanup running on the locker for \"%s\"...", dirname.c_str());
  Stub::NoOp(0, message.ToNarrow().c_str());
  state.i = 0;
  if (state.i < dir->count) {
   state.entry = &dir->entries[0];
   do {
   if (state.entry->status == 0) {
    name.AssignUtf8(state.entry->name);
    for (int j = 0; j < dir->count; ++j) {
     if (j != state.i) {
      other.AssignUtf8(dir->entries[j].name);
      if (name == other) {
       ECBase::ECString id(dir->entries[j].id);
       unsigned value = ((ECBase::ECString*)&id)->WideToLongSigned();
       if (!state.list->VectorContains(&value)) {
        Multithreading::ScopedLock lock(state.mutex, true);
        ECBase::ECString currentId(state.entry->id);
        unsigned n = ((ECBase::ECString*)&currentId)->WideToLongSigned();
        value = n;
        state.list->push_back(value);
        ECBase::ECString::Format(&message, (unsigned short*)L"QueueLockerCleanup:  file %d: \"%s\" to be removed...", n, other.c_str());
        Stub::NoOp(0, message.ToNarrow().c_str());
        break;
       }
      }
     }
    }
   }
   ++state.i;
   ++state.entry;
   } while (state.i < dir->count);
  }
  {
   Multithreading::ScopedLock lock(state.mutex, true);
   if (state.list->first == 0) result = 0;
   else result = state.list->last - state.list->first;
  }
  ECBase::ECString::Format(&message, (unsigned short*)L"QueueLockerCleanup:  %d duplicate files to be removed from locker", result);
  Stub::NoOp(0, message.ToNarrow().c_str());
 } else {
  Stub::NoOp(0, "QueueLockerCleanup:  no directory available");
 }
 return result;
}
