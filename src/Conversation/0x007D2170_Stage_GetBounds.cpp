#include <xmmintrin.h>

namespace Gff4 {
struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct StructReader {
    void* image;
    unsigned int imageSize;
    unsigned int unk8;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
};
}

struct Vector3 { float x, y, z; };

struct Quaternion {
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

__declspec(align(16)) struct BoundsVec4 {
    float x, y, z, w;
};

struct BoundsVec4u {
    float x, y, z, w;
    __forceinline BoundsVec4u() {}
    __forceinline BoundsVec4u(float a,float b,float c): x(a),y(b),z(c) {}
};

class Stage {
public:
    void* data;
    unsigned size;

    unsigned GetPlaceCount();
    void* GetPlaceAt(void* out, unsigned int index);
    unsigned GetCameraCount();
    void* GetCameraAt(void* out, unsigned int index);
    char GetBounds(float* stagePosition, const Quaternion* stageOrientation, float* outMin, float* outMax);
};

// FUNCTION: 0x007D2170
char Stage::GetBounds(float* stagePosition, const Quaternion* stageOrientation, float* outMin, float* outMax)
{
    unsigned placeCount = GetPlaceCount();
    unsigned cameraCount = GetCameraCount();
    if (placeCount + cameraCount < 1)
        return 0;

    outMin[0] = 65505.0f;
    outMin[1] = 65505.0f;
    outMin[2] = 65505.0f;
    outMax[0] = -65505.0f;
    outMax[1] = -65505.0f;
    outMax[2] = -65505.0f;

    unsigned i = 0;
    if (placeCount > 0) {
        do {
            BoundsVec4u def(0.0f,0.0f,0.0f);
            BoundsVec4u vec;
            Gff4::StructReader local40;
            Gff4::StructReader* sr = (Gff4::StructReader*)GetPlaceAt(&local40, i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4* r = (BoundsVec4*)Quaternion::RotateVector((Vector3*)&rot, stageOrientation, (const Vector3*)&vec);
            __m128 v = _mm_add_ps(*(__m128*)r, *(__m128*)stagePosition);
            *(__m128*)outMin = _mm_min_ps(*(__m128*)outMin, v);
            *(__m128*)outMax = _mm_max_ps(*(__m128*)outMax, v);
            ++i;
        } while (i < placeCount);
    }

    i = 0;
    if (cameraCount > 0) {
        do {
            BoundsVec4u def(0.0f,0.0f,0.0f);
            BoundsVec4u vec;
            Gff4::StructReader local20;
            Gff4::StructReader* sr = (Gff4::StructReader*)GetCameraAt(&local20, i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4* r = (BoundsVec4*)Quaternion::RotateVector((Vector3*)&rot, stageOrientation, (const Vector3*)&vec);
            __m128 v = _mm_add_ps(*(__m128*)stagePosition, *(__m128*)r);
            *(__m128*)outMin = _mm_min_ps(*(__m128*)outMin, v);
            *(__m128*)outMax = _mm_max_ps(*(__m128*)outMax, v);
            ++i;
        } while (i < cameraCount);
    }

    outMin[0] = outMin[0] - 1.0f;
    outMin[1] = outMin[1] - 1.0f;
    outMin[2] = outMin[2] - 1.0f;
    outMax[0] = outMax[0] + 1.0f;
    outMax[1] = outMax[1] + 1.0f;
    outMax[2] = outMax[2] + 1.0f;
    return 1;
}
