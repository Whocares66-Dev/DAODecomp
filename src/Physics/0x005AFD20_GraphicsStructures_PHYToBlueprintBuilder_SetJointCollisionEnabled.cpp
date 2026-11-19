namespace GraphicsStructures {
class PHYJointBlueprint {
public:
    char pad0[0x78];
    unsigned char unk78;
};

class PHYToBlueprintBuilder {
public:
    void SetJointCollisionEnabled(bool enabled);
private:
    char pad0[0x28];
    PHYJointBlueprint* joint;
};
}

// FUNCTION: 0x005AFD20
void GraphicsStructures::PHYToBlueprintBuilder::SetJointCollisionEnabled(bool enabled)
{
    if (joint)
        joint->unk78 = enabled;
}
