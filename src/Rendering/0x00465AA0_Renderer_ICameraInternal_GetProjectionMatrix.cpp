#include <xmmintrin.h>

namespace Math {
struct Matrix4x4f {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    Matrix4x4f() {}
    __forceinline Matrix4x4f(const Matrix4x4f &m) {
        row0 = m.row0;
        row1 = m.row1;
        row2 = m.row2;
        row3 = m.row3;
    }
};
}

namespace Renderer {
class ICameraInternal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void BuildProjection();
    int pad0[0x20 / 4];
    unsigned char projectionDirty;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    int pad34[(0x40 - 0x34) / 4];
    Math::Matrix4x4f projection;
    Math::Matrix4x4f GetProjectionMatrix();
};
}
// FUNCTION: 0x00465AA0
Math::Matrix4x4f Renderer::ICameraInternal::GetProjectionMatrix()
{
    if (projectionDirty) {
        BuildProjection();
        projectionDirty = 0;
    }
    return projection;
}
