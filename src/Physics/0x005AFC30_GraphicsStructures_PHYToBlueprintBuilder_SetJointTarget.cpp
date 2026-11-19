namespace ECBase {
class ECString {
public:
    void Assign(void* s);
};
}

namespace GraphicsStructures {
class PHYJoint {
public:
    char pad0[0x7c];
    ECBase::ECString target;
};

class PHYToBlueprintBuilder {
public:
    void SetJointTarget(void* wideTarget);
private:
    char pad0[0x28];
    PHYJoint* joint;
};
}

// FUNCTION: 0x005AFC30
void GraphicsStructures::PHYToBlueprintBuilder::SetJointTarget(void* wideTarget)
{
    if (joint)
        joint->target.Assign(wideTarget);
}
