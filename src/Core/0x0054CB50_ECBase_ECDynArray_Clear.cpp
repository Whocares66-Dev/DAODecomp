#include <vector>

struct Elem12A {
    int a;
    float b;
    unsigned char c;
    unsigned char d;
    Elem12A() : a(0), b(0.0f), c(0), d(0) {}
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

// FUNCTION: 0x0054CB50
void ECBase::ECDynArray<Elem12A>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<Elem12A>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
