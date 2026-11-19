namespace Physics {
class ShapePrototype {
public:
    char pad0[0xd0];
    unsigned int collisionMask;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeCollisionMask(unsigned int maskBits0);
private:
    char pad0[0x20];
    Physics::ShapePrototype* shape;
};
}

// FUNCTION: 0x005AF8A0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionMask(unsigned int maskBits0)
{
    if (shape)
        shape->collisionMask = maskBits0;
}
