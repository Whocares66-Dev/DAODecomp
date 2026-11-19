namespace ECBase {
struct Elem12A {
    int a;
    float b;
    bool c;
    bool d;
    Elem12A() : a(0), b(0.0f), c(false), d(false) {}
};
}

namespace std {
template<class T> struct vector {
    void resize(unsigned int n, T value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void ResizeZeroFilled(unsigned int count);
};
}

// FUNCTION: 0x00541AA0
void ECBase::ECDynArray<ECBase::Elem12A>::ResizeZeroFilled(unsigned int count)
{
    std::vector<ECBase::Elem12A>::resize(count, ECBase::Elem12A());
}
