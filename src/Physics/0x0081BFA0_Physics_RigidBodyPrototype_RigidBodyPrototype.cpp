namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Vector3 {
namespace Zero {
extern float s_vector[3];
extern unsigned int s_guard;
}
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
struct ZeroCopy {
    float v[3];
    ZeroCopy() {
        if ((Vector3::Zero::s_guard & 1) == 0) {
            Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
            Vector3::Zero::s_vector[0] = 0.0f;
            Vector3::Zero::s_vector[1] = 0.0f;
            Vector3::Zero::s_vector[2] = 0.0f;
        }
        v[0] = Vector3::Zero::s_vector[0];
        v[1] = Vector3::Zero::s_vector[1];
        v[2] = Vector3::Zero::s_vector[2];
    }
};
struct Tail {
    int pad;
    int i50;
    bool b54;
    float f58;
    float f5C;
    int i60;
    Tail() {
        i50 = -1;
        b54 = true;
        f58 = 10.0f;
        i60 = 0;
        f5C = 0.0f;
    }
};
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    std::vector<void*> v4;
    std::vector<void*> v14;
    std::vector<void*> v24;
    int pad2[0xc / 4];
    ZeroCopy zc;
    Tail tail;
    std::wstring name;
    RigidBodyPrototype();
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
};
}

// FUNCTION: 0x0081BFA0
Physics::RigidBodyPrototype::RigidBodyPrototype()
{
}
