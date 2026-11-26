namespace GraphicsStructures {
class ObjectNodeWeapontrailBlueprint {
public:
    char pad0[0x170];
    bool unk170;
    bool GetUseVariationTint();
};
}
// FUNCTION: 0x0058C170
bool GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetUseVariationTint()
{
    return unk170;
}
