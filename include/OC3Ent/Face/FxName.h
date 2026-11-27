#pragma once
// OC3Ent::Face::FxName: 4-byte interned string handle, no virtuals.
// Proven by FxNamedObject (+4, 4 bytes), FxLinkFn::Param (+0, 4 bytes),
// member_witness (+0x0000 dword write at 0x00A098E8), and FxName::~FxName (0x00A09A90).
namespace OC3Ent {
namespace Face {
class FxString;
class FxName {
public:
    ~FxName();  // 0x00A09A90
    FxString& GetAsString();  // 0x00A08BE0
    void FUN_00A09490(const char*);  // 0x00A09490

    void* entry;  // +0x0 pointer to interned string entry
};
}
}

typedef char FxName_size[sizeof(OC3Ent::Face::FxName) == 4 ? 1 : -1];
