namespace GraphicsStructures {
class PHYToBlueprintBuilderData {
public:
    char pad0[0xb4];
    unsigned int d6TwistFlags;
};

class PHYToBlueprintBuilder {
public:
    void SetD6TwistMotionOrDistanceFlags(unsigned int motion);
private:
    char pad0[0x28];
    PHYToBlueprintBuilderData* d6Data;
};
}

// FUNCTION: 0x005AEF30
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistMotionOrDistanceFlags(unsigned int motion)
{
    if (d6Data)
        d6Data->d6TwistFlags = motion;
}
