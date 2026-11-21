#pragma once
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__declspec(nothrow) int** __fastcall FUN_0090F280(int**);
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: __declspec(nothrow) GRefCountBaseImpl() throw(); __declspec(nothrow) bool SetRefCountMode(unsigned int); virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GEvent { public: __declspec(nothrow) GEvent(bool, bool) throw(); ~GEvent() throw(); };
class GLock { public: char pad[0x14]; void Lock(); void Unlock(); };
class GFxResource { public: void Release(); };
class GFxResourceLib { public: class ResourceSlot; };
class ResourceKey { public: virtual void f0(); virtual void f1(); virtual void f2(int); };
class ResourceSlotMap { public: void FUN_0090B410(ResourceKey**); };
class ResourceLibData { public: char pad[0x14]; GLock lock; ResourceSlotMap map; };
struct RefData { char pad[8]; LONG refs; };
struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };
struct Ref { int unk0, unk4; RefOps* ops; };
struct KeyOps { void* unk0; void (__thiscall *add)(void*, int); void (__thiscall *release)(void*, int); };
struct KeyObject { KeyOps* ops; };
struct Key { KeyObject* object; int value; __forceinline Key() : object(0), value(0) {} __forceinline ~Key() throw() { if (object) ((ResourceKey*)object)->f2(value); } };
struct Shared { union { int* p; RefData* ptr; }; __declspec(nothrow) __forceinline Shared() throw() { FUN_0090F280(&p); } __forceinline ~Shared() throw() { RefData* p = ptr; if (!(InterlockedExchangeAdd(&p->refs,-1)-1)) GMemory::Free(p); } };
struct RefPtr { union { Ref* p; ResourceLibData* ptr; }; __declspec(nothrow) __forceinline RefPtr() { _ReadWriteBarrier(); p = 0; } __forceinline ~RefPtr() throw() { if (ptr) { typedef void (__fastcall *Fn)(ResourceLibData*, int); Fn* v = *(Fn**)((char*)ptr+8); v[1](ptr,0); } } };
class GFxResourceLib::ResourceSlot : public GRefCountBase<GFxResourceLib::ResourceSlot> { public:
 RefPtr unk10; int unk14; union { int unk18; GFxResource* resource; }; Key key; Shared unk24; GEvent event;
 ResourceSlot(Ref*, const Key&) throw(); virtual ~ResourceSlot() throw();
};










