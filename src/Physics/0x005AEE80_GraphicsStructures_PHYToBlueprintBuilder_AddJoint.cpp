namespace Physics {
class RigidBodyPrototype {
public:
    void AddJoint(void* joint);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void AddJoint();
private:
    int pad0[7];
    Physics::RigidBodyPrototype* unk1C;
    int unk20;
    int unk24;
    void* unk28;
    int unk2C;
};
}

// FUNCTION: 0x005AEE80
void GraphicsStructures::PHYToBlueprintBuilder::AddJoint()
{
    unk1C->AddJoint(unk28);
    unk28 = 0;
    unk2C = -1;
}
