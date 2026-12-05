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
        float value;
        struct
        {
            float x, y, z, w;
        };
        int irow[4];
    };
    struct RowProxy
    {
        const __m128 *lanes;
        __forceinline RowProxy(const __m128 &v) : lanes(&v)
        {
        }
    };
    __forceinline __m128 &GetRow()
    {
        return *reinterpret_cast<__m128 *>(irow);
    }
    __forceinline void SetRow(const RowProxy &p)
    {
        _mm_store_ps(&x, *p.lanes);
    }
    __declspec(property(put = SetRow)) RowProxy row;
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
    bool operator<(const ExportValue &other) const;
    ExportValue() : valueType(4)
    {
    }
    ~ExportValue()
    {
    }
    ExportValue(void *source);
    void Init2(void *source, wchar_t *name);
    ExportValue(int *source);
    void Init(int *source, wchar_t *name);
    void *GetValuePointer();
    // the name, read through the accessor for the value type (all four fold to 0x009601A0)
    template <unsigned int Type> const wchar_t *GetName() const;
};
} // namespace GraphicsStructures
