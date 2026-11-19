namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class ObjectAttachDependency {
public:
    char pad0[0x30];
    Math::Vector4f offsetTranslation;
    void SetOffsetTranslation(const void* translation);
};
}

// FUNCTION: 0x00542EA0
void GraphicsStructures::ObjectAttachDependency::SetOffsetTranslation(const void* translation)
{
    if (&offsetTranslation != translation) {
        offsetTranslation = *(const Math::Vector4f*)translation;
    }
}
