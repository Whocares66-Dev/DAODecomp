struct Nested { char pad0[0x18]; void* unk18; int pad1; int unk20; };
struct CreatorArgs { int pad0[4]; int unk10; int unk14; int unk18; int pad1; int unk20; int pad2; int unk28; int pad3[3]; int unk38; int pad4[2]; unsigned char unk44; };
struct GFxResource { void Release(); };
struct Creator { void* FUN_009D0190(void*, int, void*, void*, void*, int); };
struct GFxGradientImageResourceCreator { bool vfunction4(void*, void*, CreatorArgs*); };
// Creates a resource and replaces the resource in the output slot.
// FUNCTION: 0x009D02F0
bool GFxGradientImageResourceCreator::vfunction4(void* param1, void* param2, CreatorArgs* args) {
    int ready;
    if (args->unk44 == 0 && args->unk20 == 0) ready = 0;
    else ready = 1;
    void* x14 = (void*)args->unk14;
    void* object = (void*)args->unk10;
    void* x28 = (void*)args->unk28;
    void* x18 = ((Nested*)object)->unk18;
    void* x20 = (void*)((Nested*)object)->unk20;
    void* x38 = (void*)args->unk38;
    void* result = ((Creator*)param1)->FUN_009D0190(x38, (int)x20, x18, x28, x14, ready);
    void** slot = (void**)param2;
    if (*slot) ((GFxResource*)*slot)->Release();
    *slot = result;
    return result != 0;
}

