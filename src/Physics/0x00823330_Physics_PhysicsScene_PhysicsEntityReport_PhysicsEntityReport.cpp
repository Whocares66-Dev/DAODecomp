// Candidate for 0x00823330 Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::~PhysicsEntityReport

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[3];
};
}

namespace Physics {
namespace PhysicsScene {
template <class T>
class PhysicsEntityReport {
public:
    virtual ~PhysicsEntityReport();
    std::vector<void*> data;
};

// FUNCTION: 0x00823330
template <class T>
PhysicsEntityReport<T>::~PhysicsEntityReport() {}

template class PhysicsEntityReport<unsigned int>;
}
}
