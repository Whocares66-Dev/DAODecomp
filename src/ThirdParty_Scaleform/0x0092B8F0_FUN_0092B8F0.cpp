namespace ECBase {
class ECString {
public:
    void Assign(void* s);
};
}

namespace GraphicsStructures {
class PHYJoint {
public:
    char pad0[0x120];
    ECBase::ECString target;
};

class PHYToBlueprintBuilder {
public:
    void SetJointTarget(void* wideTarget);
private:
    char pad0[0x9c];
    PHYJoint* joint;
};
}

// FUNCTION: 0x0092B8F0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointTarget(void* wideTarget)
{
    if (joint)
        joint->target.Assign(wideTarget);
}
