namespace GraphicsStructures {
class ObjectNodeMeshBlueprint {
public:
    char pad0[0x1aa];
    bool unk1AA;
    bool GetUseVariationTint();
};
}
// FUNCTION: 0x0057CF00
bool GraphicsStructures::ObjectNodeMeshBlueprint::GetUseVariationTint()
{
    return unk1AA;
}
