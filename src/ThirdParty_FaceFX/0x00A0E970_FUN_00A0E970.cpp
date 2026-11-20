#include <new>
struct FaceFXBase {
    char pad0[0x0c];
    FaceFXBase(const FaceFXBase& o);
};
struct FaceFXObject : FaceFXBase {
    unsigned short unk0C;
    FaceFXObject(const FaceFXObject& o) : FaceFXBase(o), unk0C(o.unk0C) {}
};
// Copy-constructs a FaceFXObject in place (placement new).
// FUNCTION: 0x00A0E970
void FxFace_CopyConstructAt(void* mem, const FaceFXObject* src) {
    new (mem) FaceFXObject(*src);
}
