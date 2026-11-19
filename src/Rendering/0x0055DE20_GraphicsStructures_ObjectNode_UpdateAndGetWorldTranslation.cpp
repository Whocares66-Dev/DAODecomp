namespace Math {
struct Vector4f {
    float x, y, z, w;
};
struct Matrix4x4f {
    Vector4f row0, row1, row2, row3;
};
}

namespace GraphicsStructures {
class SubNode {
public:
    virtual void Update(int flags);
};

class OwnerNode {
public:
    int pad0;
    SubNode sub;  // at +0x4
};

class ObjectNode {
public:
    int pad0[0x60 / 4];
    Math::Matrix4x4f worldMatrix;  // at +0x60
    int pad1[(0x154 - 0x60 - 0x40) / 4];
    OwnerNode* owner;  // at +0x154
    void UpdateAndGetWorldTranslation(float* pos4);
};
}

// FUNCTION: 0x0055DE20
void GraphicsStructures::ObjectNode::UpdateAndGetWorldTranslation(float* pos4)
{
    owner->sub.Update(0);
    pos4[0] = worldMatrix.row0.w;
    pos4[1] = worldMatrix.row1.w;
    pos4[2] = worldMatrix.row2.w;
    pos4[3] = worldMatrix.row3.w;
}
