// Candidate for 0x00838DC0 Physics::PhysicsTriggerReport::PhysicsTriggerReport. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class NxUserTriggerReport {
public:
    virtual void onTrigger() = 0;
    virtual ~NxUserTriggerReport();
};

namespace Physics {
class PhysicsTriggerReport : public NxUserTriggerReport {
public:
    PhysicsTriggerReport();
    virtual void onTrigger();
    int unk4;
};
}

// FUNCTION: 0x00838DC0
Physics::PhysicsTriggerReport::PhysicsTriggerReport()
{
    unk4 = 0;
}
