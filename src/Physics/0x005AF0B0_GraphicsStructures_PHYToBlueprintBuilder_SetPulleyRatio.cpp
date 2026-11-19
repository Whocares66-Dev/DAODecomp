namespace GraphicsStructures {
struct PHYBlueprintData {
    char pad0[0xc8];
    float pulleyRatio;
};

class PHYToBlueprintBuilder {
public:
    void SetPulleyRatio(float ratio);
private:
    char pad0[0x28];
    PHYBlueprintData* data;
};
}

// FUNCTION: 0x005AF0B0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyRatio(float ratio)
{
    if (data)
        data->pulleyRatio = ratio;
}
