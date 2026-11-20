#include <windows.h>
class GLock { public: char pad[0x14]; void Lock(); void Unlock(); };
class GEvent { public: ~GEvent() throw(); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
class GFxResource { public: void Release(); };
namespace GMemory { void __stdcall Free(void*); }
class GFxResourceLib { public: class ResourceSlot; };
class ResourceKey { public: virtual void f0(); virtual void f1(); virtual void f2(int); };
class ResourceSlotMap { public: void FUN_0090B410(ResourceKey**); };
class ResourceLibData { public: char pad[0x14]; GLock lock; ResourceSlotMap map; };
struct RefData { char pad[8]; LONG refs; };
struct LibRef { ResourceLibData* ptr; __forceinline ~LibRef() throw() { if (ptr) { typedef void (__fastcall *Fn)(ResourceLibData*, int); Fn* v = *(Fn**)((char*)ptr+8); v[1](ptr,0); } } };
struct KeyRef { ResourceKey* key; int value; __forceinline ~KeyRef() throw() { if (key) key->f2(value); } };
struct DataRef { RefData* ptr; __forceinline ~DataRef() throw() { RefData* p = ptr; if (!(InterlockedExchangeAdd(&p->refs,-1)-1)) GMemory::Free(p); } };
class GFxResourceLib::ResourceSlot : public GRefCountBaseImpl {
public:
 LibRef lib; int state; GFxResource* resource; KeyRef key; DataRef data; GEvent event;
 virtual ~ResourceSlot() throw();
};
// Releases the slot's resource and associated references.
// FUNCTION: 0x0090BBA0
GFxResourceLib::ResourceSlot::~ResourceSlot() throw() {
 GLock* lock = &lib.ptr->lock;
 lock->Lock();
 if (!(volatile int&)state) { ResourceKey** k = &key.key; lib.ptr->map.FUN_0090B410(k); }
 else if ((GFxResource* volatile&)resource) resource->Release();
 lock->Unlock();
}


