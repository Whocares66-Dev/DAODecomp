#include "Graphics/IBaseObject.h"
namespace EC { namespace Cutscene { class Actor; } }

#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)

#include "Math/VectorUA4f.h"
#include "Quaternion.h"  // verified class header (tools/adopt.py)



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
    float* pf = (float*)Math::VectorUA4f::UnitW();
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
                bool r = actH->AttachEffectObject(selfH);
                fields.crustApplied = r;
                if (r) {
                    actH->BindEmittersToPhysics(selfH);
                    reinterpret_cast<ActorAdvanceFields*>(actor)->crustActorIds.push_back(fields.actorId);
                }
            }
        }
    }
    if (fields.crustApplied) {
        Graphics::IBaseObject* h = GetModelHandle();
        if (h != 0)
            h->SetFlagBits(1);
    }
    unsigned idx = 0;
    for (;;) {
        Action** p = fields.actions.RawFirst();
        if (idx >= fields.actions.size()) {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action* cur = fields.actions[idx];
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (fields.actions[idx]->start <= t + 0.0001) {
            if (fields.actions[idx]->stop >= t - 0.0001) {
                if (!flag) {
                    // Advance tests the low return byte from virtual slot 0x18.
                    if (reinterpret_cast<ActionAdvancePredicate*>(fields.actions[idx])->SkipsAdvance())
                        goto next;
                }
                Action* a = fields.actions[idx];
                float tLocal = t - fields.actions[idx]->start;
                a->Update(dt, tLocal);
                fields.actions[idx]->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}
