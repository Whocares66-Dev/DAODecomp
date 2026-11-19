#include <xmmintrin.h>

namespace Math {

class VectorUA4f {
public:
    float x, y, z, w;
    VectorUA4f() {}
    VectorUA4f(const VectorUA4f& o);
    VectorUA4f(const void* src);
    void Set(float x, float y, float z, float w);
};

}

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0xba4 / 4];
    int selectedKind;
    int pad1[(0xbc8 - 0xba8) / 4];
    float treeScale;
    Math::VectorUA4f treePos;
    int pad2[(0xc5c - 0xbdc) / 4];
    Math::VectorUA4f colorMultiplier;
    int pad3[(0xcc0 - 0xc6c) / 4];
    __m128 m0cc0;
    __m128 m0cd0;
    __m128 m0ce0;
    __m128 m0cf0;
    Math::VectorUA4f rotationTrigValues;
    float windMatrixOffset;
    void SetInstanceConstants(void* instance);
};

// FUNCTION: 0x0052DFA0
void SpeedTreeModel::SetInstanceConstants(void* instance)
{
    char* src = (char*)instance;
    windMatrixOffset = *(float*)(src + 0x68);
    treeScale = *(float*)(src + 0x64);
    Math::VectorUA4f local;
    local.x = *(float*)(src + 0x20);
    local.y = *(float*)(src + 0x24);
    local.z = *(float*)(src + 0x28);
    local.w = 1.0f;
    treePos.Math::VectorUA4f::VectorUA4f(local);
    treePos.w = *(float*)(src + 0x60);
    m0cc0 = *(__m128*)(src + 0x90);
    m0cd0 = *(__m128*)(src + 0xa0);
    m0ce0 = *(__m128*)(src + 0xb0);
    m0cf0 = *(__m128*)(src + 0xc0);
    rotationTrigValues.Math::VectorUA4f::VectorUA4f(src + 0xd0);

    switch (selectedKind) {
    case 1:
        colorMultiplier.Set(*(float*)(src + 0x30), *(float*)(src + 0x34),
                            *(float*)(src + 0x38), *(float*)(src + 0x3c));
        return;
    case 2:
        colorMultiplier.Set(*(float*)(src + 0x40), *(float*)(src + 0x44),
                            *(float*)(src + 0x48), *(float*)(src + 0x4c));
        return;
    case 4:
    case 8:
    case 0x100:
        colorMultiplier.Set(*(float*)(src + 0x50), *(float*)(src + 0x54),
                            *(float*)(src + 0x58), *(float*)(src + 0x5c));
        return;
    }
}

}
