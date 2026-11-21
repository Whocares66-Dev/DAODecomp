#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct ResourcePair {
    GFxResource* first;
    GFxResource* second;
    void Set(GRefCountBaseImpl* param1, GRefCountBaseImpl* param2);
};

// FUNCTION: 0x0090D5F0
void ResourcePair::Set(GRefCountBaseImpl* param1, GRefCountBaseImpl* param2)
{
    if (param1 != 0) param1->AddRef();
    if (param2 != 0) param2->AddRef();
    if (first != 0) first->Release();
    if (second != 0) second->Release();
    second = (GFxResource*)param2;
    first = (GFxResource*)param1;
}
