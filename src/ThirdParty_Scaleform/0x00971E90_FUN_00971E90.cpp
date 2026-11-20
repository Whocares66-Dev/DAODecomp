struct GFxLogConstants { int v; GFxLogConstants(const GFxLogConstants& o) : v(o.v) {} };
struct GFxButtonCharacterDef;
struct GFxButtonCharacter {
    int unk0;
    int unk4;
    int unk8;
    GFxButtonCharacter* Init(GFxButtonCharacterDef* def, int a, int* b, GFxLogConstants c);
};
void* __stdcall GMemory_Alloc(unsigned int size);
struct GFxButtonCharacterDef {
    virtual void v0();
    GFxButtonCharacter* vfunction9(int* param_1, GFxLogConstants param_2, int param_3);
};
// FUNCTION: 0x00971E90
GFxButtonCharacter* GFxButtonCharacterDef::vfunction9(int* param_1, GFxLogConstants param_2, int param_3) {
    GFxButtonCharacter* p = (GFxButtonCharacter*)GMemory_Alloc(0xbc);
    if (p != 0) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return p->Init(this, param_3, param_1, param_2);
    }
    return 0;
}
