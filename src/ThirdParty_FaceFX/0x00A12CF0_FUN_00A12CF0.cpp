struct Inner { void Copy(Inner* other); };
struct Outer {
    int unk0;
    Inner inner;
    Outer* FUN_00A12CF0(Outer* other);
};

// FUNCTION: 0x00A12CF0
Outer* Outer::FUN_00A12CF0(Outer* other) {
    if (this != other) this->inner.Copy(&other->inner);
    return this;
}
