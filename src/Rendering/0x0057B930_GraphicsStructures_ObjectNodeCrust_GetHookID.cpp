namespace GraphicsStructures {
class ObjectNodeCrust {
public:
    char pad0[0x180];
    int unk180;
    int GetHookID();
};
}
// FUNCTION: 0x0057B930
int GraphicsStructures::ObjectNodeCrust::GetHookID()
{
    return unk180;
}
