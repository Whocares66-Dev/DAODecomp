namespace GraphicsStructures {
struct PulleyData {
    char pad0[0xcc];
    unsigned int pulleyFlags;
};

class PHYToBlueprintBuilder {
public:
    void SetPulleyFlags(unsigned int flags);
private:
    char pad0[0x28];
    PulleyData* pulleyData;
};
}

// FUNCTION: 0x005AF100
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyFlags(unsigned int flags)
{
    if (pulleyData)
        pulleyData->pulleyFlags = flags;
}
