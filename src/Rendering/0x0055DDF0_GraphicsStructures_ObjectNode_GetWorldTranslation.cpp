namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x60 / 4];
    float worldMatrix[4][4];  // at +0x60, row-major
    void GetWorldTranslation(float* pos4);
};
}

// FUNCTION: 0x0055DDF0
void GraphicsStructures::ObjectNode::GetWorldTranslation(float* pos4)
{
    pos4[0] = worldMatrix[0][3];
    pos4[1] = worldMatrix[1][3];
    pos4[2] = worldMatrix[2][3];
    pos4[3] = worldMatrix[3][3];
}
