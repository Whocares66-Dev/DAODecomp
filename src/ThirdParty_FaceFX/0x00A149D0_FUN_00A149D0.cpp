#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxNamedObject {
public:
    FxNamedObject();
    virtual ~FxNamedObject();
    int unk4;
};
class FxBone : public FxNamedObject {
public:
    volatile float unk8; float unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    void* operator new(size_t n) { return FxAlloc(n); }
    void operator delete(void*);
    FxBone() : unk8(0.0), unkC(0.0), unk10(0.0), unk14(1.0), unk18(0.0), unk1C(0.0), unk20(0.0), unk24(0.0), unk28(0.0), unk2C(0.0) {}
};
}}
// Allocates and initializes a bone.
// FUNCTION: 0x00A149D0
OC3Ent::Face::FxBone* FUN_00A149D0_impl() { return new OC3Ent::Face::FxBone; }


