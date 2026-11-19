struct Elem12A {
    int a;
    float b;
    char c;
    char d;
};

struct Guard {
    Guard() {}
    ~Guard();
};

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n, T v);
};
}

namespace ECBase {
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    int pad0;
    Elem12A* first;
    Elem12A* last;
    Elem12A* capacityEnd;
    Guard guard;
};
}

// FUNCTION: 0x00541A10
ECBase::ECDynArray::ECDynArray(unsigned int count)
    : first(0), last(0), capacityEnd(0)
{
    if (count > 0) {
        Elem12A v;
        v.a = 0;
        v.b = 0.0f;
        v.c = 0;
        v.d = 0;
        ((std::vector<Elem12A>*)this)->resize(count, v);
    }
}
