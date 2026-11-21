#pragma once

class NxControllerShapeHitAction;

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
    NxControllerShapeHitAction* unk4;
};
}
