namespace GraphicsStructures {
struct Joint {
    char pad0[0x70];
    float maxForce;
};

class PHYToBlueprintBuilder {
public:
    void SetJointMaxForce(float maxForce);
private:
    char pad0[0x28];
    Joint* joint;
};
}

// FUNCTION: 0x005AFCE0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxForce(float maxForce)
{
    if (joint)
        joint->maxForce = maxForce;
}
