struct Achievement;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int Count() const { if (begin == 0) return 0; return (end - begin) / 0x124; }
    int unk0;
    int begin;
    int end;
};
}

class OnlineFeatures {
public:
    unsigned char HasAchievementByIndex(unsigned int index);
    int pad0[0x6ef0 / 4];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A5C0
unsigned char OnlineFeatures::HasAchievementByIndex(unsigned int index)
{
    if (index < achievements.Count()) {
        return *((unsigned char*)achievements.At(index) + 0x10c);
    }
    return 0;
}
