#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

// FUNCTION: 0x005567E0
void ECBase::ECDynArray<float>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
