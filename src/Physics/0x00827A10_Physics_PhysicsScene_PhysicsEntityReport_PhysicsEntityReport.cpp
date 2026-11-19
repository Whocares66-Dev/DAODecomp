namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}

namespace Physics {
namespace PhysicsScene {
template <class T>
class PhysicsEntityReport {
public:
    PhysicsEntityReport(unsigned int a);
    virtual ~PhysicsEntityReport();
    std::vector<void*> data;
    int unk14;
};

// FUNCTION: 0x00827A10
template <class T>
PhysicsEntityReport<T>::PhysicsEntityReport(unsigned int a) : data(0) {
    unk14 = a;
}

template class PhysicsEntityReport<unsigned int>;
}
}
