#pragma once
#include <xmmintrin.h>

namespace Math { struct AABB { float min[3]; float max[3]; void DistanceSquared(const float* p); }; }
#include <vector>
struct unk_8byte { int value; float distance; };
class CCameraFixedPolicy;
class ILayoutPolicy {
public:
    __forceinline ILayoutPolicy() : unk4(2) {}
    virtual ~ILayoutPolicy();
    virtual void Decide(int, const float*, CCameraFixedPolicy*, int*) = 0;
    int unk4;
};
class CCameraFixedPolicy : public ILayoutPolicy {
public:
    CCameraFixedPolicy();
    virtual ~CCameraFixedPolicy();
    virtual void Decide(int param1, const float* param2, CCameraFixedPolicy* param3, int* out);
    static float __stdcall DistanceXY(const float* pos, CCameraFixedPolicy* self);
    void AddThreshold(int value, float distance);
    std::vector<unk_8byte> thresholds;
};




