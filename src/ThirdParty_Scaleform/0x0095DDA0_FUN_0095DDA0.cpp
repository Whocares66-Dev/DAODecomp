#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct RefPayload { int count; GRefCountBaseImpl* object; };
struct RefInput { void*** base; RefPayload* payload; };
class ResourceRef { public: void* vtable; int unk4; GFxResource* unk8; void Assign(const RefInput& other); };
// FUNCTION: 0x0095DDA0
void ResourceRef::Assign(const RefInput& other)
{
    vtable = *other.base;
    RefPayload* source = other.payload;
    if (source->count == 0 && source->object != 0)
        source->object->AddRef();
    if (unk4 == 0 && unk8 != 0)
        unk8->Release();
    unk4 = source->count;
    unk8 = (GFxResource*)source->object;
}
