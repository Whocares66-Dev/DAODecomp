#include <vector>
#include <utility>

namespace std {
template<> struct pair<unsigned int, float> {
    unsigned int first;
    float second;
    pair();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x00618800
void ECBase::ECDynArray<std::pair<unsigned int, float> >::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<std::pair<unsigned int, float> >().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
