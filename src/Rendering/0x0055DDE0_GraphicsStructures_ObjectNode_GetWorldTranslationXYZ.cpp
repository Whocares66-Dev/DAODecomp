// Candidate for 0x0055DDE0 GraphicsStructures::ObjectNode::GetWorldTranslationXYZ. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
struct Matrix4x4f {
    int unk0[16];
    void GetTranslationDivW(float* out);  // 0x0053CA70, ret 4
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x60 / 4];
    Math::Matrix4x4f worldMatrix;  // at +0x60
    void GetWorldTranslationXYZ(float* xyz);
};
}

// FUNCTION: 0x0055DDE0
void GraphicsStructures::ObjectNode::GetWorldTranslationXYZ(float* xyz)
{
    worldMatrix.GetTranslationDivW(xyz);
}
