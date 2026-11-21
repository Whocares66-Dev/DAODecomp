#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics {
unsigned int __cdecl FromNxTriggerFlags(unsigned int*);
class TriggerEventObj { public: virtual ~TriggerEventObj() {} };
__declspec(align(16)) class TriggerEventObjImp : public TriggerEventObj {
public:
 int unk04[7];
 float f20,f24,f28;
 int unk2C[5];
 float f40,f44,f48;
 int unk4C;
 NxShape* shape54;
 int unk58[3];
 TriggerEventObjImp() : f20(0), f24(0), f28(0), f40(0), f44(0), f48(0) {}
 ~TriggerEventObjImp() {}
};
class TriggerShape {
public:
 virtual void vf00();
 virtual void vf04(TriggerEventObjImp*, unsigned int, TriggerEventObjImp*, unsigned int, unsigned int);
};
class PhysicsTriggerReport : public NxUserTriggerReport {
public:
 virtual void onTrigger(NxShape& a, NxShape& b, NxTriggerFlag flags);
 TriggerShape* unk4;
};
}
// FUNCTION: 0x00838EB0
void Physics::PhysicsTriggerReport::onTrigger(NxShape& a, NxShape& b, NxTriggerFlag flags)
{
 if (unk4) {
  TriggerEventObjImp evA, evB;
  evA.shape54 = &a;
  evB.shape54 = &b;
  unsigned int f = FromNxTriggerFlags((unsigned int*)&flags);
  unk4->vf04(&evA, a.getGroupsMask().bits0, &evB, b.getGroupsMask().bits0, f);
 }
}

