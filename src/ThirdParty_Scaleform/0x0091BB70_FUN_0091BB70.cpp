#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GLock { public: void Lock(); void Unlock(); };
struct Pair { int flag; GFxResource* resource; };
struct Args { unsigned* key; Pair* value; };
typedef struct { void FUN_0091A010(Args*, unsigned); } Table;
typedef struct { char pad0[0x70]; int unk70; char pad74[0x50]; GLock lock; char padC5[0x13]; Table table; void FUN_0091BB70(unsigned, GFxResource*); } ResourceTableOwner;
// Adds a resource to the table under a lock when required.
// FUNCTION: 0x0091BB70
void ResourceTableOwner::FUN_0091BB70(unsigned key, GFxResource* resource) {
 ResourceTableOwner* locked = 0;
 if (unk70 < 2) { locked = this; lock.Lock(); }
 Pair pair; pair.flag = 0; pair.resource = resource;
 if (resource) reinterpret_cast<GRefCountBaseImpl*>(resource)->AddRef();
 Args args; args.key = &key; args.value = &pair;
 table.FUN_0091A010(&args, (key >> 8) ^ key);
 if (!pair.flag && pair.resource) pair.resource->Release();
 if (locked) locked->lock.Unlock();
}
