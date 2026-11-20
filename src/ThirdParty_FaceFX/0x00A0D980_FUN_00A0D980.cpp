struct Inner { void FUN_00A0D770(Inner* other); };
struct Outer {
    int pad0, pad4;
    Inner inner;
    Outer* FUN_00A12CF0(Outer* other);
    Outer* FUN_00A0D980(Outer* other);
};
// Copies the outer value and its inner member.
// FUNCTION: 0x00A0D980
Outer* Outer::FUN_00A0D980(Outer* other) {
    if (this != other) {
        this->FUN_00A12CF0(other);
        this->inner.FUN_00A0D770(&other->inner);
    }
    return this;
}
