#include "GFxResource.h"  // verified class header (tools/adopt.py)
class SlotOwner { public: void FUN_0090D660(void*, unsigned); GFxResource* FUN_00960910(int*); };
struct ResourceResult { GFxResource* resource; int unk4; };
// Returns the resource selected by a tagged input, releasing the temporary reference.
// FUNCTION: 0x00960910
GFxResource* SlotOwner::FUN_00960910(int* param) {
    GFxResource* result;
    if (*param) {
        result = (GFxResource*)param[1];
        ResourceResult local = { 0, 0 };
        FUN_0090D660(&local, (unsigned)result);
        result = local.resource;
        if (result) result->Release();
    }
    else result = (GFxResource*)param[1];
    return result;
}

