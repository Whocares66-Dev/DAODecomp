// Candidate for 0x0054F5F0 GraphicsStructures::Object::SetSimulatableUserData. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetSimulatableUserData(void* value);
private:
    int pad0[0x240 / 4];
    void* simulatableUserData;
};
}

// FUNCTION: 0x0054F5F0
void GraphicsStructures::Object::SetSimulatableUserData(void* value)
{
    simulatableUserData = value;
}
