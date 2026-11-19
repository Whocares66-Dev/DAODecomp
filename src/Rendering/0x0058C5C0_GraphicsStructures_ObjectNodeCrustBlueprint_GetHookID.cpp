namespace GraphicsStructures {
class ObjectNodeCrustBlueprint {
public:
    char pad0[0x130];
    int unk130;
    int GetHookID();
};
}
// FUNCTION: 0x0058C5C0
int GraphicsStructures::ObjectNodeCrustBlueprint::GetHookID()
{
    return unk130;
}
