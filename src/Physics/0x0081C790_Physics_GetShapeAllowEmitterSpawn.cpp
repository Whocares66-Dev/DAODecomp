// Candidate for 0x0081C790 Physics::GetShapeAllowEmitterSpawn.

namespace Physics {
class ShapeInner {
public:
    char pad0[8];
    unsigned char allowEmitterSpawn;
};

class Shape {
public:
    int unk0;
    ShapeInner* inner;
};

// FUNCTION: 0x0081C790
unsigned char __cdecl GetShapeAllowEmitterSpawn(Shape* shape)
{
    if (shape != 0 && shape->inner != 0)
        return shape->inner->allowEmitterSpawn;
    return 1;
}
}
