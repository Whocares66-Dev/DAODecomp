#include <xmmintrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first; T* last; T* end;
    void push_back(const T& v);
    __forceinline unsigned Count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    static void* UnitW();
};
}

class Quaternion {
public:
    float x, y, z, w;
};

namespace Graphics { class IBaseObject { public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C(bool on);
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4(IBaseObject* object);
    virtual void vfD8();
    virtual bool vfDC(IBaseObject* object);
}; }
namespace EC { namespace Cutscene { class Actor; } }
class CutscenePlayer {
public:
    EC::Cutscene::Actor* FindActorById(int id);
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* actorList);
        virtual bool vf18();
        virtual void WantsSubsteps();
        virtual void OnBind();

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
        bool firstFrame;
        void* curves[4];
    };

    char pad_000[0x1c];
    int actorId;                              // 0x1c
    char pad_020[0x120 - 0x20];
    unsigned char field120;                   // 0x120
    char pad_121[0x130 - 0x121];
    Math::Vector4f clipTravelPosition;        // 0x130
    Quaternion clipTravelOrientation;         // 0x140
    CutscenePlayer* player;                   // 0x150
    Graphics::IBaseObject* model;                              // 0x154
    char pad_158[0x15e - 0x158];
    bool realignWanted;                       // 0x15e
    bool realignSkipsToleranceTest;           // 0x15f
    bool realigned;                           // 0x160
    bool realignForced;                       // 0x161
    char pad_162[0x4e4 - 0x162];
    float animationWeightSum;                 // 0x4e4
    char pad_4e8[0x4f8 - 0x4e8];
    std::vector<unsigned int> crustActorIds;  // 0x4f8
    int crustTarget;                          // 0x508
    bool crustApplied;                        // 0x50c
    char pad_50d[0x518 - 0x50d];
    ECBase::ECDynArray<Action*> actions;      // 0x518

    void Advance(float dt, float t, bool flag);
    void UpdateBetweenCategories(int fromCategory, int toCategory, float time);
    Graphics::IBaseObject* GetModelHandle();


};
}
}

// FUNCTION: 0x007DA1E0
void EC::Cutscene::Actor::Advance(float dt, float t, bool flag)
{
    animationWeightSum = 0.0f;
    field120 = 0;
    Math::Vector4f zero;
    *(volatile float*)&zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    *(__m128*)&clipTravelPosition = *(__m128*)&zero;
    float* pf = (float*)Math::Vector4f::UnitW();
    clipTravelOrientation.x = pf[0];
    int curCat = -1;
    clipTravelOrientation.y = pf[1];
    clipTravelOrientation.z = pf[2];
    *(volatile float*)&clipTravelOrientation.w = pf[3];
    int tgt = *(volatile int*)&crustTarget;
    realignWanted = false;
    realignSkipsToleranceTest = false;
    realignForced = false;
    if (tgt != -1 && !crustApplied) {
        Actor* actor = (Actor*)player->FindActorById(tgt);
        if (actor != 0) {
            Graphics::IBaseObject* selfH = GetModelHandle();
            Graphics::IBaseObject* actH = actor->GetModelHandle();
            if (selfH != 0 && actH != 0) {
                bool r = actH->vfDC(selfH);
                crustApplied = r;
                if (r) {
                    actH->vfD4(selfH);
                    actor->crustActorIds.push_back(actorId);
                }
            }
        }
    }
    if (crustApplied) {
        Graphics::IBaseObject* h = GetModelHandle();
        if (h != 0)
            h->vf9C(true);
    }
    unsigned idx = 0;
    for (;;) {
        Action** p = actions.first;
        if (idx >= actions.Count()) {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action* cur = actions[idx];
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (actions[idx]->start <= t + 0.0001) {
            if (actions[idx]->stop >= t - 0.0001) {
                if (!flag) {
                    if (actions[idx]->vf18())
                        goto next;
                }
                Action* a = actions[idx];
                float tLocal = t - actions[idx]->start;
                a->Update(dt, tLocal);
                actions[idx]->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}


