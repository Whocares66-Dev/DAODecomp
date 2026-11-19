namespace GraphicsStructures {
class PHYToBlueprintBuilderData {
public:
    int pad0[0x28];
    float unkA0;
    float unkA4;
};

class PHYToBlueprintBuilder {
public:
    void SetDistanceLimits(float a, float b);
private:
    int pad0[0xA];
    PHYToBlueprintBuilderData* data28;
};
}

// FUNCTION: 0x005AF040
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceLimits(float a, float b)
{
    if (data28 != 0) {
        data28->unkA4 = a;
        data28->unkA0 = b;
    }
}
