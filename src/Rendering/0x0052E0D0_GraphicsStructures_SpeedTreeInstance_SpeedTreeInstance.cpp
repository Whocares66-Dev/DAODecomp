// Candidate for 0x0052E0D0 GraphicsStructures::SpeedTreeInstance::~SpeedTreeInstance.

class CSpeedWind {
public:
    ~CSpeedWind();
};

namespace Physics {
class ISimulatable {
public:
    virtual ~ISimulatable() {}
};
}

namespace GraphicsStructures {
class SpeedTreeInstance : public Physics::ISimulatable {
public:
    virtual ~SpeedTreeInstance();
    void ReleasePhysics();
    void* ownedBuffer;
};
}

// FUNCTION: 0x0052E0D0
GraphicsStructures::SpeedTreeInstance::~SpeedTreeInstance()
{
    ReleasePhysics();
    CSpeedWind* w = (CSpeedWind*)ownedBuffer;
    if (w != 0) {
        w->~CSpeedWind();
        operator delete(w);
        ownedBuffer = 0;
    }
}
