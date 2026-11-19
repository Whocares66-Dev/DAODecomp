namespace GraphicsStructures {
class PHYBlueprintData {
public:
    char pad0[0xd0];
    float projectionA;
    float projectionB;
    char pad1[0x4];
    int projectionMode;
};

class PHYToBlueprintBuilder {
public:
    void SetRevoluteProjection(int mode, float a, float b);
private:
    char pad0[0x28];
    PHYBlueprintData* data;
};
}

// FUNCTION: 0x005AF120
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection(int mode, float a, float b)
{
    if (data)
    {
        data->projectionMode = mode;
        data->projectionA = a;
        data->projectionB = b;
    }
}
