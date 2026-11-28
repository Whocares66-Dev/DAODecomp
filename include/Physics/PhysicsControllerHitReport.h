#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

class NxControllerShapeHitAction;

namespace Physics
{
class PhysicsControllerHitReport : public NxUserControllerHitReport
{
  public:
    PhysicsControllerHitReport(); // 0x00837D30
    virtual NxControllerAction onShapeHit(const NxControllerShapeHit &hit);
    virtual NxControllerAction onControllerHit(const NxControllersHit &hit);
    NxControllerShapeHitAction *unk4;
};
} // namespace Physics
