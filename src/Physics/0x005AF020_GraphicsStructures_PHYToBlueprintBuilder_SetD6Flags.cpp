namespace GraphicsStructures {
struct PHYToBlueprintBuilderData {
    char pad0[0x1c0];
    int unk1C0;
};

class PHYToBlueprintBuilder {
public:
    void SetD6Flags(int value);
private:
    char pad0[0x28];
    PHYToBlueprintBuilderData* data;
};
}

// FUNCTION: 0x005AF020
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags(int value)
{
    if (data)
        data->unk1C0 = value;
}
