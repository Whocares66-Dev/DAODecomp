// Stand-in for the unknown object whose float at +0x14 is assigned.
struct FUN_00A13E50_this {
    int pad0[5];
    float unk14;
    void Set(float value);
};

// FUNCTION: 0x00A13E50
void FUN_00A13E50_this::Set(float value) {
    this->unk14 = value;
}
