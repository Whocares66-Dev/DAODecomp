#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

class Quaternion {
public:
    float x, y, z, w;
    float* GetYAxis(float* out);
};

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
    void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
};
}

class CCObject {
public:
    int pad0[0x48];
    Math::Vector4f position;
    int pad1[4];
    Quaternion placementRotation;
    void SetPosition(void* position, bool force);
    void SetOrientation(const __m128* v);
    unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
};

// FUNCTION: 0x00697B50
unsigned char CCObject::LoadPlacementFromStruct(void* gff4Struct, int b)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gff4Struct;
    __declspec(align(16)) float local30[3];
    __declspec(align(16)) float local20[4];
    reader->ReadFloatVector3(local30, ((Gff4::TemplateView*)reader->GetTemplateView(local20))->FindFieldById(4), &position.x);
    SetPosition(local30, false);
    Quaternion* rot = &placementRotation;
    float* pfVar1 = (float*)reader->ReadFloatVector4ById(local20, 5, rot);
    rot->x = pfVar1[0];
    rot->y = pfVar1[1];
    rot->z = pfVar1[2];
    rot->w = pfVar1[3];
    SetOrientation((const __m128*)rot->GetYAxis(local20));
    return 1;
}
