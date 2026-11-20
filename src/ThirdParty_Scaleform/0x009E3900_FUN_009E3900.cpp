struct Entry { int unk0, unk4, unk8; };
struct Container { int unk0, unk4; Entry* unk8; };
struct Iterator {
    Container* unk0; int unk4, unk8, unkC; Entry* unk10; int unk14, unk18, unk1C; bool unk20;
    bool FUN_009E3900(int (__cdecl *callback)(Entry*));
};
// Advances the iterator and computes the current value with a callback.
// FUNCTION: 0x009E3900
bool Iterator::FUN_009E3900(int (__cdecl *callback)(Entry*)) {
    unk20 = false;
    if (unk8) {
        --unk8;
        unk14 = unk18;
        int index = unk4++;
        unk10 = &unk0->unk8[index];
        unk18 = unk8 ? unk0->unk8[unk4].unk8 : unkC;
        unk1C = callback(unk10);
        return true;
    }
    return false;
}


