class GFxSprite {
public:
    int FUN_00965D10();
    char pad0[0x24];
    void* unk24;
    char pad28[0x184];
    int* unk1AC;
};

// Returns the stored value, or forwards to the object at offset 0x24.
// FUNCTION: 0x00965D10
int GFxSprite::FUN_00965D10() {
    if (unk1AC)
        return unk1AC[7];
    void* p = unk24;
    return (*(int (__thiscall **)(void*))(*(char**)p + 0x4c))(p);
}
