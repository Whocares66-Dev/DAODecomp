namespace Math {
__declspec(align(16)) class Matrix4x4f {
public:
    float m[16];
    static void FromQuaternionTranslation(Matrix4x4f* out, const void* rotation, const void* translation);
    static void Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
};
class Vector4f {
public:
    float v[4];
};
}

namespace Core {
class VectorBase {
public:
    int unk0[4];
    void GetVectorRange(void** begin, void** end);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(void* out);

    void UpdateBindPose(void* parentMatrix);

    char pad0[0x10 - 4];
    Core::VectorBase children;     // +0x10
    char pad1[0xe0 - 0x20];
    Math::Vector4f localRotation;  // +0xE0
    char pad2[0x100 - 0xf0];
    Math::Vector4f restTranslation; // +0x100
};
}

// FUNCTION: 0x0055E950
void GraphicsStructures::ObjectNode::UpdateBindPose(void* parentMatrix)
{
    Math::Matrix4x4f local90;
    Math::Matrix4x4f local50;
    Math::Matrix4x4f::FromQuaternionTranslation(&local90, &localRotation, &restTranslation);
    Math::Matrix4x4f::Multiply(&local50, (Math::Matrix4x4f*)parentMatrix, &local90);
    void* begin;
    void* end;
    children.GetVectorRange(&begin, &end);
    ObjectNode** p = (ObjectNode**)begin;
    ObjectNode** e = (ObjectNode**)end;
    while (p != e) {
        (*p)->vf48(&local50);
        ++p;
    }
}
