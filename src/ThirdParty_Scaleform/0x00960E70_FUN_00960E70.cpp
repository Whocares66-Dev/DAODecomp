#include "GFxResource.h"  // verified class header (tools/adopt.py)
struct ResourceResult;
class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); };
struct ResourceResult { GFxResource* resource; int unk4; };
__forceinline GFxResource* Resolve(SlotOwner* param, unsigned id) {
    ResourceResult result = {0, 0};
    param->FUN_0090D660((GFxResource**)&result, id);
    GFxResource* resource = result.resource;
    if (resource) resource->Release();
    return resource;
}
// Resolves a resource and returns its field at offset 0xC.
// FUNCTION: 0x00960E70
int __fastcall FUN_00960E70(int* self, void*, SlotOwner* param) {
    GFxResource* resource = !self[4] ? (GFxResource*)self[5] : Resolve(param, self[5]);
    return resource ? ((int*)resource)[3] : 0;
}
