#include "ECBase/ECString.h"
#include <vector>

struct Achievement {
    ECBase::ECString name;
    char pad1C[0x10C - sizeof(ECBase::ECString)];
    unsigned char unk10C;
    char pad10D[0x124 - 0x10D];
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline unsigned GetCount() const {
        return size();
    }
    __forceinline T& At(unsigned i) {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
    static T s_default;
};
}

class OnlineFeatures {
public:
    unsigned char HasAchievementByName(const ECBase::ECString& name);
private:
    char pad0[0x6EF0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A610
unsigned char OnlineFeatures::HasAchievementByName(const ECBase::ECString& name)
{
    for (unsigned i = 0; i < achievements.GetCount(); ++i) {
        if (achievements.At(i).name == name)
            return achievements.At(i).unk10C;
    }
    return 0;
}
