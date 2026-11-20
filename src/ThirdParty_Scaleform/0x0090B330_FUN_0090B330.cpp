#include <intrin.h>
class GRefCountBaseImpl {
public:
 GRefCountBaseImpl() throw();
 bool SetRefCountMode(unsigned int);
 virtual ~GRefCountBaseImpl() throw();
 int unk4, unk8, unkC;
};
class GEvent { public: GEvent(bool, bool) throw(); };
int** __fastcall FUN_0090F280(int**);
struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };
struct Ref { int unk0, unk4; RefOps* ops; };
struct KeyOps { void* unk0; void (__thiscall *add)(void*, int); void (__thiscall *release)(void*, int); };
struct KeyObject { KeyOps* ops; };
struct Key { KeyObject* object; int value; __forceinline Key() : object(0), value(0) {} };
struct Shared { int* p; __forceinline Shared() throw() { FUN_0090F280(&p); } };
struct RefPtr { Ref* p; __forceinline RefPtr() { _ReadWriteBarrier(); p = 0; } };
namespace GFxResourceLib {
class ResourceSlot : public GRefCountBaseImpl {
public:
 RefPtr unk10; int unk14, unk18; Key key; Shared unk24; GEvent event;
 ResourceSlot(Ref*, const Key&) throw();
 virtual ~ResourceSlot() throw();
};
}
// Initializes a resource slot and retains its resource and key.
// FUNCTION: 0x0090B330
GFxResourceLib::ResourceSlot::ResourceSlot(Ref* p, const Key& k) throw() : key(), event(false, false)
{
 SetRefCountMode(1);
 if (p) p->ops->add(p);
 if (unk10.p) unk10.p->ops->release(unk10.p, 0);
 unk10.p = p;
 unk14 = 0; unk18 = 0;
 if (k.object) k.object->ops->add(k.object, k.value);
 if (key.object) key.object->ops->release(key.object, key.value);
 key = k;
}





