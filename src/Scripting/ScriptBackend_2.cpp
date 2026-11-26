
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

// best attempt, score 0 (0 = match), Claude Haiku (subscription): score 56 (52 bytes differ, first at +0). Shape: ctor EffectMatcherVector(0) on this (ecx=this, push 0, ret 4), then struct {int p1; int p2; int unk8; uchar p3} built from the 3 args, PushBack(this,&rec), return this, ret 0xc. Missing: the EH frame (push -1 / __ehhandler / fs:[0]) and /GS cookie, plus the state store [esp+0x24]=0 between the rec stores and PushBack. Tried: (1) plain struct: no frame (score 56); (2) struct with inline empty dtor: still no frame; (3) out-of-line dtor ~EffectFilterRec(): frame and cookie appear, state store, but the original has no dtor call or state reset at the end (score 82); (4) ctor plus inline empty dtor: no frame. Suspect: a local with a non-empty dtor whose call is elided in the original, not reproduced. Not an LTCG case (ecx=this on entry). Name check not reached: the function is a ScriptBackend member returning this, so the name is not the problem here.
class EffectMatcherVector {
public:
    EffectMatcherVector(unsigned int count);
    ~EffectMatcherVector();
    void PushBack(void* item);
};

class EffectFilter : public EffectMatcherVector {
public:
    EffectFilter(int param1, int param2, unsigned char param3);
};

struct EffectFilterRec {
    int param1;
    int param2;
    unsigned char param3;
};

// From src/Scripting/0x0047EB30_ScriptBackend_ForScript_IncrementAchievementCountByID.cpp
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

// From src/Scripting/0x006741E0_ScriptBackend_MakeEffectFilter.cpp
// FUNCTION: 0x006741E0
EffectFilter::EffectFilter(int param1, int param2, unsigned char param3) : EffectMatcherVector(0)
{
    EffectFilterRec rec;
    rec.param1 = param1;
    rec.param2 = param2;
    rec.param3 = param3;
    PushBack(&rec);
}
