// Candidate for 0x0047A260 OnlineFeatures::ClearAchievementStatus.

class Achievement;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk00;
    int first;
    int last;
    int Count() {
        return first == 0 ? 0 : (last - first) / 0x124;
    }
    void* At(unsigned int index);
};
}

class OnlineFeatures {
public:
    void ClearAchievementStatus(int index);
private:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A260
void OnlineFeatures::ClearAchievementStatus(int index)
{
    if (index >= 0) {
        if (index < achievements.Count()) {
            void* p = achievements.At(index);
            *((unsigned char*)p + 0x10f) = 0;
        }
    }
}
