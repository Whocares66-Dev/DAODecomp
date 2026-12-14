#pragma once
// Physics::PhysicsTriggerReport, the scene's NxUserTriggerReport (PhysicsScene
// +0xC4), 8 bytes: constructor 0x00838DC0 (the vftable, then +4 = 0), onTrigger
// 0x00838EB0 (it forwards to the handler at +4 when set).
// PhysicsScene::SetTriggerReport 0x008224F0 stores the handler (through the
// folded dword setter at +4).
#ifndef WIN32
#define WIN32
#endif
#include <NxUserContactReport.h>
namespace Physics
{
class IPhysicsTriggerReport;
class PhysicsTriggerReport : public NxUserTriggerReport
{
  public:
    PhysicsTriggerReport(); // 0x00838DC0
    virtual void onTrigger(NxShape &triggerShape, NxShape &otherShape,
                           NxTriggerFlag status); // 0x00838EB0
    void SetHandler(IPhysicsTriggerReport *h);    // 0x00837BF0 (folded Stub::SetDword_0x4)
    IPhysicsTriggerReport *handler;               // +0x04
};
} // namespace Physics
