// Candidate for 0x00A11050 FUN_00A11050. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent {
namespace Face {

struct FxNullLinkFnEntry {
    float first;
    float second;
};

class FxNullLinkFn {
public:
    char pad0[0x30];
    FxNullLinkFnEntry* table;
    float vfunction8(int index);
};

}
}

// FUNCTION: 0x00A11050
float OC3Ent::Face::FxNullLinkFn::vfunction8(int index)
{
    return this->table[index].second;
}
