namespace Physics {
class ShapePrototype {
public:
    void SetPose(int a, int b);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapePose(int a, int b);
private:
    char pad0[0x20];
    Physics::ShapePrototype* shape;
};
}

// FUNCTION: 0x005AEDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePose(int a, int b)
{
    if (shape)
        shape->SetPose(a, b);
}
