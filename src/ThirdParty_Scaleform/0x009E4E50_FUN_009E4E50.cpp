struct Entry { int unk0, unk4; };
struct Storage { int pad[3]; Entry** unkC; };
typedef struct {
    Storage* unk0; unsigned unk4; unsigned unk8; int unkC;
    Entry* unk10; int unk14, unk18, unk1C; bool unk20;
    bool FUN_009E4E50(int (__cdecl *fn)(Entry*));
} Iterator;
// Advances the iterator and applies a callback to the current entry.
// FUNCTION: 0x009E4E50
bool Iterator::FUN_009E4E50(int (__cdecl *fn)(Entry*)) {
    unk20 = false;
    if (unk8) {
        --unk8;
        unk14 = unk18;
        unsigned i = unk4++;
        unk10 = &unk0->unkC[i >> 6][i & 63];
        unk18 = unk8 ? unk0->unkC[unk4 >> 6][unk4 & 63].unk0 : unkC;
        unk1C = fn(unk10);
        return true;
    }
    return false;
}


