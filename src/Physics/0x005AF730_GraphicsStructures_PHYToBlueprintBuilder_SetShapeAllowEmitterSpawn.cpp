namespace Physics {
class ShapePrototype {
public:
    int pad0[0xdc / 4];
    bool allowEmitterSpawn;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeAllowEmitterSpawn(bool allow);
private:
    char pad0[0x20];
    Physics::ShapePrototype* shape;
};
}

// FUNCTION: 0x005AF730
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeAllowEmitterSpawn(bool allow)
{
    if (shape)
        shape->allowEmitterSpawn = allow;
}
