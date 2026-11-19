namespace GraphicsStructures {
class ObjectNodePointLightBlueprint {
public:
    char pad0[0x15f];
    bool unk15F;
    bool GetUseVariationTint();
};
}
// FUNCTION: 0x0055F3F0
bool GraphicsStructures::ObjectNodePointLightBlueprint::GetUseVariationTint()
{
    return unk15F;
}
