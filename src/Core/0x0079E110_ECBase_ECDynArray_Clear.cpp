#include <vector>
#include <utility>
#include "ECBase/ECDynArray.h"

struct CCVisualEffect;

namespace std {
template<> struct pair<unsigned int, CCVisualEffect*> {
    unsigned int first;
    CCVisualEffect* second;
    pair() {}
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
