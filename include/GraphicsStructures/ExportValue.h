#pragma once
#include <xmmintrin.h>
#include <wchar.h>
#pragma intrinsic(wcscmp)
namespace GraphicsStructures
{
class ExportValue
{
  public:
    union {
        __m128 row;
        float value;
        struct
        {
            float x, y, z, w;
        };
        int irow[4];
    };
    union {
        float *target;
        int *intTarget;
    };
    int pad14;
    int unk18, unk1C;
    wchar_t *name;
    int pad24;
    unsigned int valueType;
    int pad2C;
    __declspec(noinline) void Set(float *source);
    __declspec(noinline) void Init(float *source);
    void InitScalar(float *source);
    void Init(const float *source);
    void InitScalar2(float *source, wchar_t *name);
    void Init2(float *source, wchar_t *name);
    void Init(void *source);
    void Init(int *source);
    bool operator<(void *other);
    ExportValue(void *source);
    void Init2(void *source, wchar_t *name);
    ExportValue(int *source);
    void Init(int *source, wchar_t *name);
    void *GetValuePointer();
};
} // namespace GraphicsStructures
