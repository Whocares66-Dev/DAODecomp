
namespace OC3Ent { namespace Face {
class FxObject {
public:
    FxObject();
    virtual ~FxObject();
};
}}

struct FxObject { void FUN_00A0F520(const char*, int, int); void vfunction4(void* p); };

// From src/ThirdParty_FaceFX/0x00A12A00_FUN_00A12A00.cpp
// FUNCTION: 0x00A12A00
OC3Ent::Face::FxObject::FxObject()
{
}

// From src/ThirdParty_FaceFX/0x00A12A20_FUN_00A12A20.cpp
// FUNCTION: 0x00A12A20
void FxObject::vfunction4(void* p) { ((FxObject*)p)->FUN_00A0F520("FxObject", 0, 0); }
