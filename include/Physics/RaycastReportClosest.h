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
    char pad_0004[0x14];  // +0x4 nothing proves a field here
    float closestDistance;  // +0x18 (onHit 0x00821F10 compares against it); extent 0x1C
    virtual bool onHit(const NxRaycastHit& hit);  // 0x00821F10
};
}
