// Candidate for 0x00A10D60 FUN_00A10D60. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent {
namespace Face {

class FxName {
public:
    const char* GetAsString();
    int unk0;
    int unk4;
};

class FxLinkFn {
public:
    virtual const char* vfunction7(int index);
    char pad4[0x10];
    FxName* names;   // +0x14, 8-byte elements
};

}
}

// FUNCTION: 0x00A10D60
const char* OC3Ent::Face::FxLinkFn::vfunction7(int index)
{
    FxName* item = names + index;
    return item->GetAsString();
}
