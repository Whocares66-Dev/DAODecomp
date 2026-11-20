#include <vector>
#include <utility>

struct CCVisualEffect;

namespace std {
template<> struct pair<unsigned int, CCVisualEffect*> {
    unsigned int first;
    CCVisualEffect* second;
    pair() {}
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x0079E110
void ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<std::pair<unsigned int, CCVisualEffect*> >().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
