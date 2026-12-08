#pragma once
// Physics::PhysicsTriggerReport, the scene's NxUserTriggerReport (PhysicsScene
// +0xC4), 8 bytes: constructor 0x00838DC0 (the vftable, then +4 = 0), onTrigger
// 0x00838EB0 (it forwards to the handler at +4 when set).
// PhysicsScene::SetTriggerReport 0x008224F0 stores the handler (through the
// folded dword setter at +4).
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
// PhysX's NxMath.h refuses windows.h's min/max macros (Multithreading/Mutex.h
// brings windows.h): set them aside
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserContactReport.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
namespace Physics
{
class IPhysicsTriggerReport;
class PhysicsTriggerReport : public NxUserTriggerReport
{
  public:
    PhysicsTriggerReport(); // 0x00838DC0
    virtual void onTrigger(NxShape &triggerShape, NxShape &otherShape,
                           NxTriggerFlag status); // 0x00838EB0
    void SetHandler(IPhysicsTriggerReport *h);                     // 0x00837BF0 (folded Stub::SetDword_0x4)
    IPhysicsTriggerReport *handler;                                // +0x04
};
} // namespace Physics
