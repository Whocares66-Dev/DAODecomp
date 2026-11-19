// Candidate for 0x0087DD00 Input::DeviceStates::DeviceStates.
// Experiment 4: an empty cleanup base (EBO, at +0) constructed from InitHelper(this), so it is the
// first unwind entry after InitHelper; the vector member at +0x1c is entry 1.

namespace std {
template<class T>
struct vector {
    int pad[5];
    vector(unsigned int n) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct Quad {
    unsigned int a, b, c, d;
};

namespace Stub {
struct Zero {
    int v[4];
    Quad* ZeroDwords_0_4_8_C();
};
}

namespace Input {
class DeviceStates;

struct StateGuard {
    StateGuard(int) {}
    void _Free() throw();
    ~StateGuard() { _Free(); }
};

class DeviceStates : StateGuard {
public:
    DeviceStates();
    ~DeviceStates() throw() {}
    static void* Get();
    void* GetRawInputDevice();
    void* InitEvents(Quad q);
    void AddRawInputDevice();
    static int InitHelper(DeviceStates* self);
private:
    int pad0[7];
    std::vector<unsigned int> rawVec;
};
}

__forceinline int Input::DeviceStates::InitHelper(DeviceStates* self)
{
    Stub::Zero buf;
    Quad* z = buf.ZeroDwords_0_4_8_C();
    Quad q = *z;
    self->InitEvents(q);
    return 0;
}

// FUNCTION: 0x0087DD00
Input::DeviceStates::DeviceStates() : StateGuard(InitHelper(this)), rawVec(0)
{
    AddRawInputDevice();
}
