namespace Physics {
class RigidBodyPrototype {
public:
    RigidBodyPrototype();
private:
    char pad0[0x80];
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void BeginCollisionObject();
private:
    int pad0[7];
    Physics::RigidBodyPrototype* unk1C;
};
}

// FUNCTION: 0x005AED30
void GraphicsStructures::PHYToBlueprintBuilder::BeginCollisionObject()
{
    unk1C = new Physics::RigidBodyPrototype();
}
