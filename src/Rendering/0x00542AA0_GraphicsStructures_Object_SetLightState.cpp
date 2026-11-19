// Candidate for 0x00542AA0 GraphicsStructures::Object::SetLightState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetLightState(void* lightState);
private:
    int pad0[0x30c / 4];
    void* lightState;
};
}

// FUNCTION: 0x00542AA0
void GraphicsStructures::Object::SetLightState(void* lightState)
{
    this->lightState = lightState;
}
