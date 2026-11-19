namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0xa0];
    int unkA0;
    int* GetModelSpaceMatrix();
};
}
// FUNCTION: 0x0053CBC0
int* GraphicsStructures::ObjectNode::GetModelSpaceMatrix()
{
    return &unkA0;
}
