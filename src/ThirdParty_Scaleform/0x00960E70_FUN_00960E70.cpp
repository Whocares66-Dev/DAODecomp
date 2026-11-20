struct ResourceResult;
struct GFxResource { int pad0[3]; int unkC; void Release(); void FUN_0090D660(ResourceResult*, unsigned); };
struct ResourceResult { GFxResource* resource; int unk4; };
__forceinline GFxResource* Resolve(GFxResource* param, unsigned id) {
    ResourceResult result = {0, 0};
    param->FUN_0090D660(&result, id);
    GFxResource* resource = result.resource;
    if (resource) resource->Release();
    return resource;
}
// Resolves a resource and returns its field at offset 0xC.
// FUNCTION: 0x00960E70
int __fastcall FUN_00960E70(int* self, void*, GFxResource* param) {
    GFxResource* resource = !self[4] ? (GFxResource*)self[5] : Resolve(param, self[5]);
    return resource ? resource->unkC : 0;
}
