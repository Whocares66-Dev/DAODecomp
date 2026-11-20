// Candidate for 0x00837D30 Physics::PhysicsControllerHitReport::PhysicsControllerHitReport.

class NxUserControllerHitReport {
public:
    virtual int onShapeHit(void* hit) = 0;
    virtual int onControllerHit(void* param_1) = 0;
    virtual ~NxUserControllerHitReport();
};

namespace Physics {
class PhysicsControllerHitReport : public NxUserControllerHitReport {
public:
    PhysicsControllerHitReport();
    virtual int onShapeHit(void* hit);
    virtual int onControllerHit(void* param_1);
    int unk4;
};
}

// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
}
