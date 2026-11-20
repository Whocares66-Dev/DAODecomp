#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

// FUNCTION: 0x0086CDC0
void ECBase::ECDynArray<unsigned int>::Clear(bool freeMemory)
{
    if (freeMemory) {
        clear();
        std::vector<unsigned int>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
