class GFxASCharacter {
public:
    void* unk0;
    void* unk4;
    void FUN_0097BCF0(int, void*);
};
typedef void* (__thiscall *GetFn)(void*);
typedef void (__thiscall *AddFn)(void*);
typedef void (__fastcall *ReleaseFn)(void*, int);
typedef void (__thiscall *SetFn)(void*, int, void*);
// Updates the character's associated reference when its owner is available.
// FUNCTION: 0x0097BCF0
void GFxASCharacter::FUN_0097BCF0(int a, void* b) {
    char* owner = (char*)this - 0x6c;
    void* p = (*(GetFn**)owner)[0xd8/4](owner);
    if (p) {
        (*(AddFn**)((char*)p + 8))[0](p);
        (*(SetFn**)((char*)p + 0x10))[0x3c/4]((char*)p + 0x10, a, b);
        if (b) (*(AddFn**)((char*)b + 8))[0](b);
        if (unk4) (*(ReleaseFn**)((char*)unk4 + 8))[1](unk4, 0);
        unk4 = b;
        (*(ReleaseFn**)((char*)p + 8))[1](p, 0);
    }
}

