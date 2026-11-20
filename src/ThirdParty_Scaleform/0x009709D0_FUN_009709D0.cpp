struct GFxButtonCharacter {
    char pad[0x4c];
    char* unk4C;
    int FUN_0097ED00(int*);
    bool FUN_009709D0(void*, int**, void*);
};
struct GFxValue { char pad[0x10]; unsigned flags; };
struct GFxContext { char pad[0xe8]; GFxValue* unkE8; char padEC[0x1a4]; int unk290; };
struct GFxArg { char pad[0x78]; GFxContext* unk78; };
struct GFxOutput { void FUN_00984200(int); };
// Tests a value against the button and forwards the request when appropriate.
// FUNCTION: 0x009709D0
bool GFxButtonCharacter::FUN_009709D0(void* arg, int** value, void* output) {
    if ((unsigned char)(((GFxValue*)*value)->flags >> 29) & 1) {
        GFxButtonCharacter* owner = (GFxButtonCharacter*)((char*)this - 0x6c);
        void** vtable = *(void***)owner;
        if (((bool (__thiscall *)(void*, int, void*, int))vtable[0x3d])(owner, owner->FUN_0097ED00((int*)value), output, 0)) return true;
    }
    if (unk4C) {
        void* p = unk4C + 0x10;
        return ((bool (__thiscall *)(void*, void*, int**, void*))(*(void***)p)[6])(p, arg, value, output);
    }
    if (arg && *value == (int*)((GFxArg*)arg)->unk78->unkE8) {
        ((GFxOutput*)output)->FUN_00984200(((GFxArg*)arg)->unk78->unk290);
        return true;
    }
    return false;
}

