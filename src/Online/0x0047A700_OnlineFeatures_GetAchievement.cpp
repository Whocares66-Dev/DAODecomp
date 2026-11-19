// Candidate for 0x0047A700 OnlineFeatures::GetAchievement.

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int Size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    int unk0;
    T* first;
    T* last;
};
}

class OnlineFeatures {
public:
    class Achievement {
    public:
        Achievement();
        ~Achievement();
        char pad[0x124];
    };
    class AchievementInfo {
    public:
        AchievementInfo(const AchievementInfo& src);
    };
    void* GetAchievement(void* out, int index);
private:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A700
void* OnlineFeatures::GetAchievement(void* out, int index)
{
    volatile int dead = 0;
    if (index >= 0) {
        if (index < (int)achievements.Size()) {
            void* src = achievements.At(index);
            ((AchievementInfo*)out)->AchievementInfo::AchievementInfo(*(AchievementInfo*)src);
            return out;
        }
    }
    Achievement tmp;
    ((AchievementInfo*)out)->AchievementInfo::AchievementInfo(*(AchievementInfo*)&tmp);
    return out;
}
