namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeVolume(float volume);
private:
    char pad0[0x20];
    void* shape;
};
}

// FUNCTION: 0x005AF940
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeVolume(float volume)
{
    if (shape)
        *(float*)((char*)shape + 0xd8) = volume;
}
