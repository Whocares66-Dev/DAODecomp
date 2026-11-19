class Achievement;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
    int unk0;
    T* begin;
    T* end;
};
}

class OnlineFeatures {
public:
    unsigned char UnlockAchievementByIndex(unsigned int index);
};

class Achievement {
public:
    int pad0[0x10c / 4];
    unsigned char locked;
    int v110;
    int v114;
};

class ScriptBackend {
public:
    int pad0[0x6ef0 / 4];
    ECBase::ECDynArray<Achievement> achievements;
    bool ForScript_IncrementAchievementCountByID(unsigned int index, int inc);
};

// FUNCTION: 0x0047EB30
bool ScriptBackend::ForScript_IncrementAchievementCountByID(unsigned int index, int inc)
{
    ECBase::ECDynArray<Achievement>* arr = &achievements;
    if (arr->begin != 0) {
        int count = ((int)arr->end - (int)arr->begin) / 0x124;
        if (index < (unsigned int)count) {
            unsigned char locked = arr->At(index)->locked;
            arr->At(index)->v114 += inc;
            if (arr->At(index)->v114 >= arr->At(index)->v110) {
                arr->At(index)->v114 = arr->At(index)->v110;
                if (!locked) {
                    reinterpret_cast<OnlineFeatures*>(this)->UnlockAchievementByIndex(index);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
