#pragma once
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
void operator delete(void*) throw();
namespace std {
class string { public: int pad0; union { char buf[16]; char* ptr; } storage; unsigned size, capacity; ~string() { if (capacity >= 16) operator delete(storage.ptr); capacity=15; size=0; storage.buf[0]=0; } const char* c_str() const { return capacity >= 16 ? storage.ptr : storage.buf; } };
class wstring { public:
 int pad0; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned size, capacity;
 wstring(); ~wstring(); wstring& operator=(const wstring&); wstring operator+(const wchar_t*) const; string FUN_004C3AE0();
};
}
struct Handle;
namespace EclipsePrivate {
class CContentBank { public:
 virtual ~CContentBank(); virtual bool Load(); virtual bool PrecacheGroup(void*, bool); virtual bool Precache(bool); virtual unsigned GetMemoryUsedKB(); virtual bool GetGroupProperty(std::wstring*, std::wstring*, int*);
 std::wstring CContentBank_data; char pad20[0x4c - 0x20];
};
class CContentBank_FMOD : public CContentBank { public:
 virtual ~CContentBank_FMOD(); virtual bool Load(); virtual bool PrecacheGroup(void*, bool); virtual bool Precache(bool); virtual unsigned GetMemoryUsedKB(); virtual bool GetGroupProperty(std::wstring*, std::wstring*, int*); void Unload();
 Handle* handle;
};
}
#define nameData CContentBank_data.storage.buf
#define nameRes CContentBank_data.capacity
