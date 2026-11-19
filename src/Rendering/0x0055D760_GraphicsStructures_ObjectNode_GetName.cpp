// Candidate for 0x0055D760 GraphicsStructures::ObjectNode::GetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    void* GetAddress_0xC0();  // 0x00571510, ret 0
};

namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x174 / 4];
    Stub* blueprint;  // at +0x174
    void* GetName();
};
}

// FUNCTION: 0x0055D760
void* GraphicsStructures::ObjectNode::GetName()
{
    return blueprint->GetAddress_0xC0();
}
