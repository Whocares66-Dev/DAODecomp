// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: 0 instruction bytes differ; only two erroneous name checks remain. tools/daodb.py names_agree checks the FUN_00A0E770 address embedded in compiler-generated __ehhandler and __ehfuncinfo names against their own addresses 0x00AC8668 and 0x00BE3EC4 before recognizing unnamed symbols. All 183 bytes and checked EH code match. Inline GetString helper fixes esi and constructor/assignment scheduling; cached-bound for loop fixes initialization order; volatile access only on length-zero store fixes FxFree push scheduling without moving subsequent loads. Tried helper boundaries, signedness, local ordering, comma expressions, volatile members, throw specs, pointer qualifiers and allocation types; natural variants retain the push at +0x50 instead of +0x57. No source names fabricated to bypass checker bug.
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
class FxName {
public:
    FxName(const char*);
    ~FxName();
    FxName& FUN_00A099C0(const FxName&);
    int unk0;
};
}}
struct Entry {
    char* unk0; unsigned int unk4; unsigned int unk8; OC3Ent::Face::FxName unkC;
    __forceinline const char* GetString() {
        if (!unk0) {
            char* data = (char*)OC3Ent::Face::FxAlloc(16);
            char* old = unk0;
            unk0 = data;
            unsigned int size = unk4;
            unk4 = 16;
            (volatile unsigned int&)unk8 = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        unk0[unk8] = 0;
        return unk0;
    }
};
class FUN_00A0E770_Class {
public:
    Entry* unk0; int unk4; unsigned int unk8;
    void FUN_00A0E770();
};
// Updates each entry's name from its string.
// FUNCTION: 0x00A0E770
void FUN_00A0E770_Class::FUN_00A0E770() {
    if (unk8 > 0) {
        unsigned int i = 0;
        unsigned int count = unk8;
        for (; i < count; ++i) {
            unk0[i].unkC.FUN_00A099C0(OC3Ent::Face::FxName(unk0[i].GetString()));
        }
    }
}



