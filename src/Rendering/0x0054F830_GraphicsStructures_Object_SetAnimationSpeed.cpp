// Candidate for 0x0054F830 GraphicsStructures::Object::SetAnimationSpeed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    void SetAnimationSpeed(double speed);
private:
    int pad0[0x2e8 / 4];
    double animationSpeed;
};
}

// FUNCTION: 0x0054F830
void GraphicsStructures::Object::SetAnimationSpeed(double speed)
{
    animationSpeed = speed;
}
