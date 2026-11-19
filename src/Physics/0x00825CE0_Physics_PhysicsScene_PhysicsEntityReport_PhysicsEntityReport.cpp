// Candidate for 0x00825CE0 Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::~PhysicsEntityReport

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[3];
};
}

struct NxSweepQueryHit;

namespace Physics {
namespace PhysicsScene {
template<class T>
class PhysicsEntityReport;

template<>
class PhysicsEntityReport<NxSweepQueryHit> {
public:
    virtual void onEvent();
    virtual ~PhysicsEntityReport();
    virtual int GetObjectId();
    std::vector<void*> data;
};

// FUNCTION: 0x00825CE0
PhysicsEntityReport<NxSweepQueryHit>::~PhysicsEntityReport() {
}
}
}
