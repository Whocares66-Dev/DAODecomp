struct Elem16;

namespace std {
template <class T>
struct list {
    static void* _Buyheadnode();
};
}

struct Quad {
    int a, b, c, d;
};

namespace Input {
class DeviceStates {
public:
    int unk0;
    void* unk4;
    int unk8;
    Quad q;

    void* InitEvents(Quad v);
};
}

// FUNCTION: 0x0087DAC0
void* Input::DeviceStates::InitEvents(Quad v) {
    unk4 = std::list<Elem16>::_Buyheadnode();
    q = v;
    unk8 = 0;
    return this;
}
