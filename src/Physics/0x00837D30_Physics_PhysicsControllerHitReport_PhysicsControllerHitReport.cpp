// Candidate for 0x00837D30 Physics::PhysicsControllerHitReport::PhysicsControllerHitReport.

class NxUserControllerHitReport {
public:
    virtual void onShapeHit() = 0;
    virtual void onControllerHit() = 0;
    virtual void vf08();
};

namespace Physics {
class PhysicsControllerHitReport : public NxUserControllerHitReport {
public:
    PhysicsControllerHitReport();
    virtual void onShapeHit();
    virtual void onControllerHit();
    int unk4;
};
}

// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
}
