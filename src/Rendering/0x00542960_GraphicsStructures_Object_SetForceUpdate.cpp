// Candidate for 0x00542960 GraphicsStructures::Object::SetForceUpdate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetForceUpdate(bool force);
private:
    int pad0[0xEC / 4];
    unsigned short unkEC;
    bool forceUpdate;
};
}

// FUNCTION: 0x00542960
void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}
