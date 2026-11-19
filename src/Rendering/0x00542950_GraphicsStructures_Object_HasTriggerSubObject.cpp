// Candidate for 0x00542950 GraphicsStructures::Object::HasTriggerSubObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class TriggerSubObject;

class Object {
public:
    bool HasTriggerSubObject();
private:
    int pad0[0x240 / 4];
    TriggerSubObject* triggerSubObject;
};
}

// FUNCTION: 0x00542950
bool GraphicsStructures::Object::HasTriggerSubObject()
{
    return triggerSubObject != 0;
}
