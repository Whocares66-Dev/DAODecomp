// Candidate for 0x0054F6D0 GraphicsStructures::Object::SetApplyAnimationTrees. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetApplyAnimationTrees(bool value);
private:
    int pad0[0x2a0 / 4];
    bool applyAnimationTrees;
};
}

// FUNCTION: 0x0054F6D0
void GraphicsStructures::Object::SetApplyAnimationTrees(bool value)
{
    applyAnimationTrees = value;
}
