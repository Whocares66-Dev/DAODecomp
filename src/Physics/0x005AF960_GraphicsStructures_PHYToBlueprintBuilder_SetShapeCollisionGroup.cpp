namespace Physics {
class ShapePrototype {
public:
    char pad0[0xd4];
    unsigned int collisionGroup;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeCollisionGroup(unsigned int group);
private:
    char pad0[0x20];
    Physics::ShapePrototype* shape;
};
}

// FUNCTION: 0x005AF960
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionGroup(unsigned int group)
{
    if (shape)
        shape->collisionGroup = group;
}
