namespace OC3Ent { namespace Face {
namespace FxName { extern int NullName; }
} }
struct Inner {
    int a;
    void FUN_00A099C0(int* p);
};
struct Outer {
    int pad0, pad4;
    Inner inner;
    int* unkC;
    void FUN_00A12EB0(int* other);
};
// Sets the referenced name pointer at +0xC (or the shared null name) and forwards to the helper.
// FUNCTION: 0x00A12EB0
void Outer::FUN_00A12EB0(int* other) {
    if (other) {
        unkC = other;
        inner.FUN_00A099C0(other + 1);
    } else {
        inner.FUN_00A099C0(&OC3Ent::Face::FxName::NullName);
    }
}
