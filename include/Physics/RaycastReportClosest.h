#pragma once
// Physics::RaycastReportClosest: an NxUserRaycastReport that keeps the closest hit (onHit 0x00821F10).
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxUserRaycastReport.h"
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics {
class RaycastReportClosest : public NxUserRaycastReport {
public:
    RaycastReportClosest(void* o, unsigned a, unsigned b, float d)
        : owner(o), unk8(a), unkC(b), unk10(0), dist(d), closestDistance(3.4028234663852886e+38f) {}
    virtual bool onHit(const NxRaycastHit& hit);  // 0x00821F10

    void* owner;            // +0x4
    unsigned unk8;          // +0x8
    unsigned unkC;          // +0xC
    int unk10;              // +0x10
    float dist;             // +0x14
    float closestDistance;  // +0x18 (onHit 0x00821F10 compares against it); extent 0x1C
};
}
