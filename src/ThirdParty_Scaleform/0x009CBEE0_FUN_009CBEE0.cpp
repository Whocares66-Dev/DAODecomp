namespace GMemory { void __stdcall Free(void* ptr); }
struct RefThing {
    int pad[3];
    int* unkC;
    int* FUN_00419080();
};
struct Counted {
    int pad[3];
    int refCount;
};
struct Base980 {
    int unk0, unk4, unk8;
    void FUN_00980BA0(void* object, unsigned char flags);
};
struct Obj9CBEE0 : Base980 {
    int* counter;       // 0xC
    RefThing* source;   // 0x10
    int unk14, unk18;
    Counted* held;      // 0x1C
    int arr20[3];
    int unk2C;
    float unk30;
    int unk34, unk38;
    char flag3C, flag3D;
    Obj9CBEE0(RefThing* src, Counted** h);
};

// Initialises the object from a reference-counted source and a counted pointer.
// FUNCTION: 0x009CBEE0
Obj9CBEE0::Obj9CBEE0(RefThing* src, Counted** h)
{
    FUN_00980BA0(0, 0);
    counter = 0;
    source = src;
    if (src) {
        int* c = src->FUN_00419080();
        int* old = counter;
        if (old && --*old == 0)
            GMemory::Free(old);
        counter = c;
    } else {
        counter = 0;
    }
    unk14 = 0;
    unk18 = 0;
    Counted* p = *h;
    held = p;
    ++p->refCount;
    for (int i = 0; i < 3; ++i)
        arr20[i] = 0;
    unk30 = 0.0f;
    unk2C = 0;
    unk34 = 0;
    unk38 = 0;
    flag3D = 0;
    flag3C = 1;
}
