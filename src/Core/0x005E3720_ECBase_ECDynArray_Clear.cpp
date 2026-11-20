#include <vector>

struct Elem8 { int a; int b; Elem8() : a(0), b(0) {} };

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

// FUNCTION: 0x005E3720
template<class T> void ECBase::ECDynArray<T>::Clear(bool freeMemory)
{
    if (freeMemory) {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}

template void ECBase::ECDynArray<Elem8>::Clear(bool freeMemory);
