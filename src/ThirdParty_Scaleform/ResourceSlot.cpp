#include "../../include/GFxResourceLib/ResourceSlot.h"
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
#define lib unk10
#define state unk14
// Releases the slot's resource and associated references.
// FUNCTION: 0x0090BBA0
GFxResourceLib::ResourceSlot::~ResourceSlot() throw() {
 GLock* lock = &lib.ptr->lock;
 lock->Lock();
 if (!(volatile int&)state) { ResourceKey** k = (ResourceKey**)&key.object; lib.ptr->map.FUN_0090B410(k); }
 else if ((GFxResource* volatile&)resource) resource->Release();
 lock->Unlock();
}

