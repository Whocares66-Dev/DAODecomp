namespace GraphicsStructures {
class PHYBlueprintData {
public:
    char pad0[0xd8];
    int revoluteFlags;
};

class PHYToBlueprintBuilder {
public:
    void SetRevoluteFlags(int flags);
private:
    char pad0[0x28];
    PHYBlueprintData* data;
};
}

// FUNCTION: 0x005AF180
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteFlags(int flags)
{
    if (data)
        data->revoluteFlags = flags;
}
