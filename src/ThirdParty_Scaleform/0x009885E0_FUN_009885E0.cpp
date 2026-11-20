struct ScaleformRef;
struct ScaleformRefOps {
    void (__fastcall *addRef)(ScaleformRef*);
    void (__fastcall *release)(ScaleformRef*, int);
};
struct ScaleformRef { int unk0; int unk4; ScaleformRefOps* unk8; };
struct ScaleformValue {
    ScaleformRef* unk0;
    int unk4;
    short unk8;
    int unkC, unk10, unk14, unk18, unk1C;
    ScaleformValue& FUN_009885E0(const ScaleformValue& other);
};
// Copies the value and updates its reference counts.
// FUNCTION: 0x009885E0
ScaleformValue& ScaleformValue::FUN_009885E0(const ScaleformValue& other) {
    if (other.unk0) other.unk0->unk8->addRef(other.unk0);
    if (unk0) unk0->unk8->release(unk0, 0);
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    unk10 = other.unk10;
    unk14 = other.unk14;
    unk18 = other.unk18;
    unk1C = other.unk1C;
    return *this;
}
