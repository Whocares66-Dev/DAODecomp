// best attempt, score 4 (0 = match), Claude Haiku (subscription): Score 4: 0 of 87 bytes differ, so the bytes match. The only remaining item is a name check: the callee at 0x00972640 has no name in the address library (library name is empty), and the checker's names_agree in tools/daocheck.py takes the first FUN_<8 hex> component of the qualified name, so the member FUN_009728A0::FUN_00972640 is compared as FUN_009728A0 and reported WRONG. Declaring it as a free function fails (MSVC rejects __thiscall on free functions; the call sets ecx = object, pushes one stack argument, ret 4). Ideas not kept: a stand-in base or cast to Owner to put the name outside FUN_009728A0 (would be a made-up class, not used). Suspected truth: 0x00972640 is a __thiscall method of the class of the object at this+0x4c (FUN_009728A0 per the Init callee's class). Tool issue for the coordinator: names_agree should compare the last component (or the last FUN_ token) of a qualified name. Structure: block copy of 7 dwords to +0x14 (struct assign), obj->+0x9d8 = this->+0x3c, obj->Init(this->+0x40), obj->+0x9e0 = this->+0x44, then this->+0x48 stored to obj->+0x18 and +0x1c. Candidate in candidate.cpp matches the bytes exactly.
// Candidate for 0x00972E80 FUN_00972E80. Check: python tools/daocheck.py <this file>

struct Block28 { int v[7]; };

class FUN_009728A0 {
public:
    char pad0[0x18];
    int unk18;
    int unk1C;
    char pad1[0x9d8 - 0x20];
    int unk9D8;
    char pad2[0x9e0 - 0x9dc];
    float unk9E0;
    void Init(float value);
    void FUN_00972640(int p);
};

class Owner {
public:
    char pad0[0x14];
    Block28 block14;
    char pad1[0x3c - 0x14 - sizeof(Block28)];
    int unk3C;
    float unk40;
    float unk44;
    int unk48;
    FUN_009728A0* obj4C;
    void FUN_00972E80(int p);
};

// FUNCTION: 0x00972E80
void Owner::FUN_00972E80(int p)
{
    block14 = *(Block28*)p;
    obj4C->FUN_00972640(p);
    obj4C->unk9D8 = unk3C;
    obj4C->Init(unk40);
    obj4C->unk9E0 = unk44;
    int v = unk48;
    FUN_009728A0* o = obj4C;
    o->unk1C = v;
    o->unk18 = v;
}
