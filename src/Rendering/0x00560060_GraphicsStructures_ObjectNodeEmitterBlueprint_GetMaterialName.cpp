namespace GraphicsStructures {
class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x134];
    int unk134;
    int* GetMaterialName();
};
}
// FUNCTION: 0x00560060
int* GraphicsStructures::ObjectNodeEmitterBlueprint::GetMaterialName()
{
    return &unk134;
}
