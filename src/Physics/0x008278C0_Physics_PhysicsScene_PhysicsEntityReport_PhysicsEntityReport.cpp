// Candidate for 0x008278C0 Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::PhysicsEntityReport

#include <vector>
struct NxSweepQueryHit;



namespace Physics {
namespace PhysicsScene {
template <class T>
class PhysicsEntityReport {
public:
    PhysicsEntityReport(int a);
    virtual void onEvent();
    virtual ~PhysicsEntityReport();
    std::vector<void*> data;
    int unk10;
    int unk14;
};

// FUNCTION: 0x008278C0
template <class T>
PhysicsEntityReport<T>::PhysicsEntityReport(int a) : data(0) {
    unk14 = a;
}

template class PhysicsEntityReport<NxSweepQueryHit>;
}
}
