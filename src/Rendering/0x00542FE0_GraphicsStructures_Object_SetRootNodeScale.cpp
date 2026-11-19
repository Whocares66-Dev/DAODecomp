#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x110 / 4];
    Math::Vector4f localScale;
};

class Object {
public:
    void SetRootNodeScale(const void* scale);
private:
    int pad0[0x50 / 4];
    ObjectNode* rootNode;
    int pad1[(0xE4 - 0x54) / 4];
    bool unkE4;
    bool unkE5;
};
}

// FUNCTION: 0x00542FE0
void GraphicsStructures::Object::SetRootNodeScale(const void* scale)
{
    if (rootNode != 0) {
        unkE4 = true;
        unkE5 = true;
        *(__m128*)&rootNode->localScale = *(const __m128*)scale;
    }
}
