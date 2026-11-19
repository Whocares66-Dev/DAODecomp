namespace Physics {
class JointPrototype {
public:
    char pad0[0x74];
    float maxTorque;
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetJointMaxTorque(float torque);
private:
    char pad0[0x28];
    Physics::JointPrototype* joint;
};
}

// FUNCTION: 0x005AFD00
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxTorque(float torque)
{
    if (joint)
        joint->maxTorque = torque;
}
