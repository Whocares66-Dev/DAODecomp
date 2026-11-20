struct Inner { void Copy(Inner* other); };
struct Outer {
    int unk0; Inner inner; int unk8; int unkC; float unk10; Inner inner2;
    Outer* FUN_00A12CF0(Outer* other);
    Outer* FUN_00A13BD0(Outer* other);
};

// FUNCTION: 0x00A13BD0
Outer* Outer::FUN_00A13BD0(Outer* other) {
    if (this != other) {
        this->FUN_00A12CF0(other);
        unk8 = other->unk8;
        unkC = other->unkC;
        unk10 = other->unk10;
        inner2.Copy(&other->inner2);
    }
    return this;
}
