namespace std {
template<class T>
struct vector {
    void* first;
    void* last;
    void* end;
    vector(int alloc = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class NxUserContactReport {
public:
    virtual void onContactNotify() = 0;
    virtual ~NxUserContactReport() {}
};

namespace Physics {
class PhysicsContactReport : public NxUserContactReport {
public:
    PhysicsContactReport();
    virtual void onContactNotify();
    virtual ~PhysicsContactReport();
    std::vector<void*> contacts;
};
}

// FUNCTION: 0x0083A110
Physics::PhysicsContactReport::PhysicsContactReport() {
}
