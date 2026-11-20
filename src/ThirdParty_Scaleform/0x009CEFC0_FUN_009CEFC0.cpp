struct Value { int unk0; __forceinline Value(const Value& other) : unk0(other.unk0) {} };
struct GFxLineStyle {
    int unk0, unk4;
    Value unk8;
    void FUN_009CEFC0(int* target);
};
// Invokes the target's virtual slot 0x50 with the line style's value.
// FUNCTION: 0x009CEFC0
void GFxLineStyle::FUN_009CEFC0(int* target) {
    typedef void (__thiscall *Method)(int*, Value);
    (*(Method**)(target))[0x50 / 4](target, unk8);
}
