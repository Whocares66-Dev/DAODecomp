namespace Graphics { class IBaseObject; }
namespace EC { namespace Cutscene { class Actor; } }

// Supplement the partial declarations with the out-of-line methods used here.
#define SnapToWalkmesh(arg) SnapToWalkmesh(arg); void Advance(float, float, bool); \
    void UpdateBetweenCategories(int, int, float); Graphics::IBaseObject* GetModelHandle()
#define stageOrientation stageOrientation; EC::Cutscene::Actor* FindActorById(int)
#define resize(arg) resize(arg); void push_back(const T&)

// Action.h carries private math declarations for its stage transform.
#define Vec4 CutsceneStageVector
#define Quaternion CutsceneRotationHelper
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef Quaternion
#undef Vec4
#undef resize
#undef stageOrientation
#undef SnapToWalkmesh

#define Cross(out, a, b) Cross(out, a, b); static void* UnitW()
#include "Quaternion.h"  // verified class header (tools/adopt.py)

#undef Cross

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
struct ActorAdvanceFields {
    char pad_000[0x1c];
    int actorId;                              // 0x1c
    char pad_020[0x120 - 0x20];
    unsigned char field120;                   // 0x120
    char pad_121[0x130 - 0x121];
    __declspec(align(16)) Math::Vector4f clipTravelPosition;        // 0x130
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
    ECBase::ECDynArray<EC::Cutscene::Actor::Action*> actions;      // 0x518
};

// Action.h declares slot 0x18 as void. Advance consumes its byte result.
struct ActionAdvancePredicate {
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual bool SkipsAdvance();
};

typedef EC::Cutscene::Actor::Action CutsceneAction;

static __forceinline CutsceneAction*& ActionAt(ECBase::ECDynArray<CutsceneAction*>& actions, unsigned int index)
{
    if (index < actions.size()) {
        if (!(index < actions.size()))
            _invalid_parameter_noinfo();
        return actions._Myfirst[index];
    }
    return actions.s_default;
}

// FUNCTION: 0x007DA1E0
void EC::Cutscene::Actor::Advance(float dt, float t, bool flag)
{
    ActorAdvanceFields& fields = *reinterpret_cast<ActorAdvanceFields*>(this);
    fields.animationWeightSum = 0.0f;
    fields.field120 = 0;
    __declspec(align(16)) Math::Vector4f zero;
    *(volatile float*)&zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    *(__m128*)&fields.clipTravelPosition = *(__m128*)&zero;
    float* pf = (float*)Math::Vector4f::UnitW();
    fields.clipTravelOrientation.x = pf[0];
    int curCat = -1;
    fields.clipTravelOrientation.y = pf[1];
    fields.clipTravelOrientation.z = pf[2];
    *(volatile float*)&fields.clipTravelOrientation.w = pf[3];
    int tgt = *(volatile int*)&fields.crustTarget;
    fields.realignWanted = false;
    fields.realignSkipsToleranceTest = false;
    fields.realignForced = false;
    if (tgt != -1 && !fields.crustApplied) {
        Actor* actor = (Actor*)player->FindActorById(tgt);
        if (actor != 0) {
            Graphics::IBaseObject* selfH = GetModelHandle();
            Graphics::IBaseObject* actH = actor->GetModelHandle();
            if (selfH != 0 && actH != 0) {
                bool r = actH->vfDC(selfH);
                fields.crustApplied = r;
                if (r) {
                    actH->vfD4(selfH);
                    reinterpret_cast<ActorAdvanceFields*>(actor)->crustActorIds.push_back(fields.actorId);
                }
            }
        }
    }
    if (fields.crustApplied) {
        Graphics::IBaseObject* h = GetModelHandle();
        if (h != 0)
            h->vf9C(true);
    }
    unsigned idx = 0;
    for (;;) {
        Action** p = fields.actions._Myfirst;
        if (idx >= fields.actions.size()) {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action* cur = ActionAt(fields.actions, idx);
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (ActionAt(fields.actions, idx)->start <= t + 0.0001) {
            if (ActionAt(fields.actions, idx)->stop >= t - 0.0001) {
                if (!flag) {
                    // Advance tests the low return byte from virtual slot 0x18.
                    if (reinterpret_cast<ActionAdvancePredicate*>(ActionAt(fields.actions, idx))->SkipsAdvance())
                        goto next;
                }
                Action* a = ActionAt(fields.actions, idx);
                float tLocal = t - ActionAt(fields.actions, idx)->start;
                a->Update(dt, tLocal);
                ActionAt(fields.actions, idx)->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}


