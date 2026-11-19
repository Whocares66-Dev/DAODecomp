namespace GraphicsStructures {
class ObjectNodeCrust {
public:
    char pad0[0x184];
    int unk184;
    int GetAttachDependency();
};
}
// FUNCTION: 0x0057B950
int GraphicsStructures::ObjectNodeCrust::GetAttachDependency()
{
    return unk184;
}
