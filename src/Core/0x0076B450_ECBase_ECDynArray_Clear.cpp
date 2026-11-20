#include <vector>
#include <string>

namespace GameModePartyPicker {
struct StageEntry {
    int d[13];
    StageEntry();
    ~StageEntry();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x0076B450
template<class T> void ECBase::ECDynArray<T>::Clear(bool release)
{
    if (release) {
        this->clear();
        std::vector<T> tmp;
        tmp.swap(*this);
        return;
    }
    if (!this->empty()) {
        this->resize(0);
    }
}

template void ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear(bool release);
