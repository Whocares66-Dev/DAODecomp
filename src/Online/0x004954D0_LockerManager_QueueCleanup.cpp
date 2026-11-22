#include "Multithreading/ScopedLock.h"
void operator delete(void*) throw();
namespace std {
class string {
public:
 int unk0;
 union { char buf[16]; char* ptr; } data;
 unsigned size_, cap_;
 ~string() { if (cap_ >= 16) operator delete(data.ptr); cap_=15; size_=0; data.buf[0]=0; }
 const char* c_str() const { return cap_ >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
 int unk0;
 union { wchar_t buf[8]; wchar_t* ptr; } data;
 unsigned size_, cap_;
 wstring();
 wstring(const char*);
 ~wstring();
 string FUN_004C3AE0();
 const wchar_t* c_str() const { return cap_ >= 8 ? data.ptr : data.buf; }
};
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* end;
 void push_back(const T&);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
 ECString() {}
 ECString(const char*);
 void AssignUtf8(const char*);
 bool operator==(const ECString&);
 static void __cdecl Format(void*, unsigned short*, ...);
};
template<class T> class ECDynArray : public std::vector<T> {
public:
 void Clear(bool);
 bool VectorContains(const T*);
};
}
class String { public: long WideToLongSigned(); };
class Stub { public: static void NoOp(int, const void*); };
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
  std::wstring message;
  ECBase::ECString name;
  ECBase::ECString other;
  DirtySDK::LockerApiSortDirectory(locker->api, 4, -1);
  ECBase::ECString dirname;
  dirname.AssignUtf8((const char*)dir);
  ECBase::ECString::Format(&message, (unsigned short*)L"QueueLockerCleanup running on the locker for \"%s\"...", dirname.c_str());
  Stub::NoOp(0, message.FUN_004C3AE0().c_str());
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
       std::wstring id(dir->entries[j].id);
       unsigned value = ((String*)&id)->WideToLongSigned();
       if (!state.list->VectorContains(&value)) {
        Multithreading::ScopedLock lock(state.mutex, true);
        std::wstring currentId(state.entry->id);
        unsigned n = ((String*)&currentId)->WideToLongSigned();
        value = n;
        state.list->push_back(value);
        ECBase::ECString::Format(&message, (unsigned short*)L"QueueLockerCleanup:  file %d: \"%s\" to be removed...", n, other.c_str());
        Stub::NoOp(0, message.FUN_004C3AE0().c_str());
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
  Stub::NoOp(0, message.FUN_004C3AE0().c_str());
 } else {
  Stub::NoOp(0, "QueueLockerCleanup:  no directory available");
 }
 return result;
}
