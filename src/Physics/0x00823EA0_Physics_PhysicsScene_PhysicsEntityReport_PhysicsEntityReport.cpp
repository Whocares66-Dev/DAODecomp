// Candidate for 0x00823EA0 Physics::PhysicsScene::PhysicsEntityReport<NxShape*>::~PhysicsEntityReport

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace Physics {
namespace PhysicsScene {
class PhysicsEntityReport {
public:
    virtual ~PhysicsEntityReport();
    std::vector<void*> data;
};
}
}

// FUNCTION: 0x00823EA0
Physics::PhysicsScene::PhysicsEntityReport::~PhysicsEntityReport() {}
