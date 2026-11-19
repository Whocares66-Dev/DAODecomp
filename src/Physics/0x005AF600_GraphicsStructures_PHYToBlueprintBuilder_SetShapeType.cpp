namespace Physics {
class BoxShapePrototype {
public:
    BoxShapePrototype();
    char pad0[0xf0];
};
class CapsuleShapePrototype {
public:
    CapsuleShapePrototype();
    char pad0[0xf0];
};
class SphereShapePrototype {
public:
    SphereShapePrototype();
    char pad0[0xf0];
};
class MeshShapePrototype {
public:
    MeshShapePrototype();
    char pad0[0x110];
};
class ConvexShapePrototype {
public:
    ConvexShapePrototype();
    char pad0[0x110];
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeType(int type);
private:
    int pad0[8];
    void* shape20;
    int shapeType24;
};
}

// FUNCTION: 0x005AF600
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeType(int type)
{
    shapeType24 = type;
    switch (type) {
    case 2: shape20 = new Physics::BoxShapePrototype(); break;
    case 3: shape20 = new Physics::CapsuleShapePrototype(); break;
    case 1: shape20 = new Physics::SphereShapePrototype(); break;
    case 5: shape20 = new Physics::MeshShapePrototype(); break;
    case 4: shape20 = new Physics::ConvexShapePrototype(); break;
    }
}
