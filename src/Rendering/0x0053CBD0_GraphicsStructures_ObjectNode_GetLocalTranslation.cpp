namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x140];
    int unk140;
    int* GetLocalTranslation();
};
}
// FUNCTION: 0x0053CBD0
int* GraphicsStructures::ObjectNode::GetLocalTranslation()
{
    return &unk140;
}
