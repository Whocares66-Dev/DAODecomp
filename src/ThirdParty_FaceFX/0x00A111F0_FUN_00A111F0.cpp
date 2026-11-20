namespace OC3Ent {
namespace Face {

class FxName {
public:
    const char* GetAsString();
    int unk0;
    int unk4;
};

class FxNullLinkFn {
public:
    virtual const char* vfunction7(int index);
    char pad4[0x2c];
    FxName* names;   // +0x30, 8-byte elements
};

}
}

// FUNCTION: 0x00A111F0
const char* OC3Ent::Face::FxNullLinkFn::vfunction7(int index)
{
    FxName* item = names + index;
    return item->GetAsString();
}