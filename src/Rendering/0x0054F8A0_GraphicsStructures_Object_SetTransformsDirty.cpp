// Candidate for 0x0054F8A0 GraphicsStructures::Object::SetTransformsDirty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetTransformsDirty(bool dirty);
private:
    int pad0[0xE4 / 4];
    bool unkE4;
    bool unkE5;
};
}

// FUNCTION: 0x0054F8A0
void GraphicsStructures::Object::SetTransformsDirty(bool dirty)
{
    unkE4 = dirty;
    unkE5 = dirty;
}
