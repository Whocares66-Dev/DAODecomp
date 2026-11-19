namespace GraphicsStructures {
class ObjectNodeMeshBlueprint {
public:
    char pad0[0x1a8];
    bool unk1A8;
    bool GetByte_0x1A8();
};
}
// FUNCTION: 0x0057CEE0
bool GraphicsStructures::ObjectNodeMeshBlueprint::GetByte_0x1A8()
{
    return unk1A8;
}
