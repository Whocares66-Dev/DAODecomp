namespace GraphicsStructures {
struct PHYToBlueprintData {
    char pad0[0xb0];
    float unkB0;
    char pad1[0x100 - 0xb4];
    int unk100;
};

class PHYToBlueprintBuilder {
public:
    void SetSphericalProjectionMode(float value, int mode);
private:
    char pad0[0x28];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AF1A0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode(float value, int mode)
{
    if (data28 != 0) {
        data28->unkB0 = value;
        data28->unk100 = mode;
    }
}
