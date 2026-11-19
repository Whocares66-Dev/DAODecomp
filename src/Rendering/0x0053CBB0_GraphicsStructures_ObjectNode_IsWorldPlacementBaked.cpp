namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x179];
    bool unk179;
    bool IsWorldPlacementBaked();
};
}
// FUNCTION: 0x0053CBB0
bool GraphicsStructures::ObjectNode::IsWorldPlacementBaked()
{
    return unk179;
}
