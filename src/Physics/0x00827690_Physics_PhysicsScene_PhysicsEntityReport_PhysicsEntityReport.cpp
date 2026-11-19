// Candidate for 0x00827690 Physics::PhysicsScene::PhysicsEntityReport<NxShape*>::PhysicsEntityReport

class NxShape;

namespace std {
template <class T>
struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[3];
};
}

namespace Physics {
namespace PhysicsScene {
class PhysicsEntityReport {
public:
    PhysicsEntityReport(int a);
    virtual void onEvent();
    virtual ~PhysicsEntityReport();
    std::vector<void*> data;
    int unk10;
    int unk14;
};

// FUNCTION: 0x00827690
PhysicsEntityReport::PhysicsEntityReport(int a) : data(0) {
    unk14 = a;
}
}
}
