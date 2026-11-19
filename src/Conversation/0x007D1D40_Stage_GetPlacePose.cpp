#include <xmmintrin.h>

namespace Gff4 {
struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct StructReader {
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    void* GetTemplateView(void* out);
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
    void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
};
}

__declspec(align(16)) struct PoseVec4 {
    float x, y, z, w;
};

class Stage {
public:
    void* data;
    unsigned size;

    void FindPlaceByTag(void* out, const wchar_t* tag);
    char GetPlacePose(void* tag, float* position, float* orientation);
};

// FUNCTION: 0x007D1D40
char Stage::GetPlacePose(void* tag, float* position, float* orientation)
{
    Gff4::StructReader local;
    int tmp[4];
    PoseVec4 def;
    PoseVec4 outv;
    const wchar_t* tagStr;
    if (*(unsigned*)((char*)tag + 0x18) >= 8)
        tagStr = *(const wchar_t**)((char*)tag + 4);
    else
        tagStr = (const wchar_t*)((char*)tag + 4);
    FindPlaceByTag(&local, tagStr);
    if (local.dataPtr != 0) {
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        local.ReadFloatVector3(&outv, ((Gff4::TemplateView*)local.GetTemplateView(tmp))->FindFieldById(4), &def.x);
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 1.0f;
        *(__m128*)position = *(__m128*)&outv;
        float* p = (float*)local.ReadFloatVector4ById(tmp, 5, &def);
        orientation[0] = p[0];
        orientation[1] = p[1];
        orientation[2] = p[2];
        orientation[3] = p[3];
        return 1;
    }
    return 0;
}
