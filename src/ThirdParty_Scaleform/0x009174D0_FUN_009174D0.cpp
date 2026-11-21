#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct RCPtr { void* p; void Assign(const RCPtr& other); };
struct Source { RCPtr* first; int* pair; };
struct ResourcePair { RCPtr base; int* unk4; GFxResource* unk8; void FUN_009174D0(const Source& other); };
// Copies the pointer and ref-counted resource pair from another holder.
// FUNCTION: 0x009174D0
void ResourcePair::FUN_009174D0(const Source& other)
{
    base.Assign(*other.first);
    int* p = other.pair;
    if (*p == 0 && p[1] != 0)
        ((GRefCountBaseImpl*)p[1])->AddRef();
    if (unk4 == 0 && unk8 != 0)
        unk8->Release();
    unk4 = (int*)p[0];
    unk8 = (GFxResource*)p[1];
}
