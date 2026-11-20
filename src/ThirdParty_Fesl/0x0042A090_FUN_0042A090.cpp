struct Obj {
    int* vftable;
    unsigned char unk4;
    char pad5[0x7F];
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    unsigned char unkA8;
    char padA9[0x0F];
    unsigned char unkB8;
    char padB9[0x24];
    unsigned char unkDD;
    Obj* Init(unsigned char flag);
};
extern int PTR_FUN_00AE1BA4;
namespace ECMemory { void __cdecl Free(void* p); }

// FUNCTION: 0x0042A090
Obj* Obj::Init(unsigned char flag) {
    unk4 = 0;
    unk88 = 0;
    unk8C = 0;
    unk90 = 0;
    unk94 = 0;
    unkB8 = 0;
    unkDD = 0;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkA8 = 0;
    vftable = &PTR_FUN_00AE1BA4;
    if (flag & 1)
        ECMemory::Free(this);
    return this;
}
