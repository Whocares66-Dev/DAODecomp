struct FaceFXRefPtr {
    void* ptr;
    FaceFXRefPtr(const FaceFXRefPtr&);
    ~FaceFXRefPtr();
};
struct FxPart30 {
    int unk0, unk4, unk8;
    FxPart30(const FxPart30&);
    ~FxPart30();
};
struct FxPart3C {
    FxPart3C(const FxPart3C&);
};
struct FxObject {
    int unk0;
    FaceFXRefPtr unk4;
    float unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    int unk24, unk28, unk2C;
    FxPart30 unk30;
    FxPart3C unk3C;
    FxObject(const FxObject&);
};
// Copies an object and its owned members.
// FUNCTION: 0x00A1B720
FxObject::FxObject(const FxObject& other)
    : unk0(other.unk0), unk4(other.unk4), unk8(other.unk8), unkC(other.unkC),
      unk10(other.unk10), unk14(other.unk14), unk18(other.unk18), unk1C(other.unk1C),
      unk20(other.unk20), unk24(other.unk24), unk28(other.unk28), unk2C(other.unk2C),
      unk30(other.unk30), unk3C(other.unk3C) {}
