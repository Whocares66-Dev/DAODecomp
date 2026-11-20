// Candidate for 0x00A10D80 FUN_00A10D80. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent {
namespace Face {

class FxLinkFn {
public:
    virtual float vfunction8(int index);
    int pad4[4];            // +0x04..+0x13
    unsigned char* data14;  // +0x14: pointer to 8-byte entries, float at +4
};

}
}

// FUNCTION: 0x00A10D80
float OC3Ent::Face::FxLinkFn::vfunction8(int index)
{
    return *(float*)(data14 + 4 + index * 8);
}
