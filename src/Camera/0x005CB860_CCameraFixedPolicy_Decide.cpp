#include <xmmintrin.h>
#include <vector>

struct unk_8byte {
    int value;
    float distance;
};

class ILayoutPolicy {
public:
    ILayoutPolicy() : unk4(2) {}
    virtual ~ILayoutPolicy();
    virtual void Decide() = 0;
    int unk4;
};

__declspec(align(16)) struct AlignedPoint {
    float v[4];
};

class CCameraFixedPolicy : public ILayoutPolicy {
public:
    virtual ~CCameraFixedPolicy();
    virtual void Decide(int param1, const float* param2, CCameraFixedPolicy* param3, int* out);
    float __thiscall DistanceXY(const float* pos, CCameraFixedPolicy* self);

    std::vector<unk_8byte> thresholds;
};

template<class T>
__forceinline const T* VecData(const std::vector<T>& v)
{
    if (!v.empty())
        return &v.front();
    return 0;
}

// FUNCTION: 0x005CB860
void CCameraFixedPolicy::Decide(int param1, const float* param2, CCameraFixedPolicy* param3, int* out)
{
    unsigned count = thresholds.size();
    const unk_8byte* p = VecData(thresholds);
    if (count == 0) {
        *out = count;
        return;
    }
    AlignedPoint q;
    q.v[0] = 0.0f;
    q.v[1] = 0.0f;
    q.v[2] = 0.0f;
    if (param2 != 0) {
        *(__m128*)&q = *(const __m128*)((const char*)param2 + 0x10);
    }
    float dist = ((CCameraFixedPolicy*)param1)->DistanceXY(q.v, param3);
    unsigned idx = 0;
    while (idx < count) {
        if (dist <= p[idx].distance) {
            if (idx > 0) {
                *out = p[idx - 1].value;
            } else {
                *out = p[idx].value;
            }
            return;
        }
        ++idx;
    }
    *out = p[count - 1].value;
}
