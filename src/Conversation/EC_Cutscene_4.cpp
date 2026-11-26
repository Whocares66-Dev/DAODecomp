#include "EC/Cutscene/Actor/Action.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FBFloat32Resource.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include <new>
#include <list>
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#include "LocString.h"
#include "GameMode.h"
#include "CClientExoApp.h"
#include "Graphics/IBaseObject.h"
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

template<> void std::list<EC::Cutscene::Actor*>::push_back(EC::Cutscene::Actor* const&);

class EC::Cutscene::Actor::ActionJumpToPlace : public EC::Cutscene::Actor::Action {
public:
    virtual ~ActionJumpToPlace();
    virtual void Update(float dt, float tLocal);
    virtual void OnBind();
};

namespace {
typedef EC::Cutscene::Actor::Action Action;
}

#pragma intrinsic(_ReadWriteBarrier)

namespace Renderer {
class FrameBufferEffects {
public:
    void Add(FrameBufferEffect* effect, unsigned char sort);
};
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;


namespace EC { namespace Cutscene {
struct KeyEl {
    Renderer::FBFloat32Resource* res;
    float def;
    signed char curve;
};

struct ParamEl {
    void* target;
    float v[4];
    signed char curves[4];
};

class Actor::ActionFrameBufferEffect : public Actor::Action {
public:
    virtual ~ActionFrameBufferEffect();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    Renderer::FrameBufferEffect* effect;
    Renderer::FrameBufferResource* timeResource;
    unsigned char addedToScreenList;
    char pad2[0x38 - 0x31];
    KeyEl* keyBegin;
    KeyEl* keyEnd;
    char pad3[8];
    ParamEl* paramBegin;
    ParamEl* paramEnd;

    static KeyEl s_emptyKey;
    static ParamEl s_emptyParameter;

    __forceinline KeyEl* KeyAt(unsigned i, int off) {
        _ReadWriteBarrier();
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            return (KeyEl*)((char*)keyBegin + off);
        }
        return &s_emptyKey;
    }
    __forceinline KeyEl* DefaultAt(unsigned i, int off) {
        _ReadWriteBarrier();
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            KeyEl* found = (KeyEl*)((char*)keyBegin + off);
            _ReadWriteBarrier();
            return found;
        }
        _ReadWriteBarrier();
        return &s_emptyKey;
    }
    __forceinline KeyEl* KeyAtUncached(unsigned i, int off) {
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            return (KeyEl*)((char*)keyBegin + off);
        }
        return &s_emptyKey;
    }
    __forceinline ParamEl* ParamAt(unsigned j, int off) {
        _ReadWriteBarrier();
        if (paramBegin == 0 || j >= (unsigned)(paramEnd - paramBegin))
            return &s_emptyParameter;
        _ReadWriteBarrier();
        return (ParamEl*)((char*)paramBegin + off);
    }
    __forceinline ParamEl* ParamAtTarget(unsigned j, int off) {
        _ReadWriteBarrier();
        if (j < (paramBegin == 0 ? 0u : (unsigned)(paramEnd - paramBegin))) {
            _ReadWriteBarrier();
            return (ParamEl*)((char*)paramBegin + off);
        }
        return &s_emptyParameter;
    }
};
} }

namespace EC { namespace Cutscene {
class LookAt {
public:
    void StartPartClips();
    void ResetToNeutralNoRestart();
};

class Actor::ClipRecord {
public:
    std::wstring name, desc;
    float f38, f3C;
    int unk40;
};

class Actor::BlendGadRecord {};
typedef ECBase::ECDynArray<Actor::ClipRecord> ClipArray;

}
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<> __forceinline EC::Cutscene::Actor::Action*& ECBase::ECDynArray<EC::Cutscene::Actor::Action*>::operator[](unsigned i) {
    if (i < size()) return std::vector<EC::Cutscene::Actor::Action*>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}
namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>*, void*, const T*);
// The linked specialization receives the vector in ECX and the value on the stack.
typedef bool (__thiscall *ContainsFloat)(std::vector<float>*, const float*);
}}
template<> std::vector<float>::iterator std::vector<float>::insert(iterator, const float&);

extern double g_secondsPerAnimationFrame;

template<> void std::vector<void*>::_Tidy() throw();

namespace EC {
namespace Cutscene {
class Actor::ActionShake : public Actor::Action {
public:
    virtual ~ActionShake();
    virtual void Update(float dt, float tLocal);
    int pad28[(0x44 - 0x28) / 4];
    std::vector<void*> shakeList;
};
}
}

#define LOCSTRING_GETTEXT_VOID


namespace ECBase {
struct ECString;
}

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual bool StopAnimation(bool fadeOut, bool stopSound);
    virtual bool CancelFadeOut();
};
}

class SoundEventInstance {
public:
    unsigned char FreeEvent();
    void PinProject(bool pin);
    ~SoundEventInstance();
};

class GameModeCutscene : public GameMode {
public:
    void ClearSubtitle(ECBase::ECString* text);
};

class GameModeController {
public:
    int GetGameMode();
    __forceinline void ClearCutsceneSubtitle(LocString& line) {
        if (GetGameMode() == 5) {
            GameModeCutscene* cutscene = static_cast<GameModeCutscene*>(modes[5]);
            cutscene->ClearSubtitle(static_cast<ECBase::ECString*>(line.GetText()));
        }
    }
    char pad0[0x58];
    GameMode** modes;
};



namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool UnloadAnimSet(ECBase::ECString* p);
    static FacialAnimationManager* Get();
};
}

namespace EC {
namespace Cutscene {
class Actor::ActionSpeakLine : public Action {
public:
    virtual ~ActionSpeakLine();
    virtual void Update(float dt, float tLocal);
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void vf18();
    ECBase::ECString unk28;
    ECBase::ECString unk44;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char pad63;
    SoundEventInstance* unk64;
    char pad68[8];
    LocString unk70;
};
}
}

namespace EC { namespace Cutscene { class Actor; } }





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

// Keep the Windows SDK bit-test declarations distinct from intrin.h.
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

extern int DAT_00adef14;
extern float DAT_00adef18;

struct Tmp {
    int d[4];
    ~Tmp() {}
};

class EC::Cutscene::Actor::ActionJumpToCamera : public EC::Cutscene::Actor::Action {
public:
    ActionJumpToCamera(void* reader, void* actor);
    virtual ~ActionJumpToCamera();
    virtual void Update(float dt, float tLocal);
    ECBase::ECString name;
    unsigned char f44;
    bool f45;
    unsigned char f46;
    char pad47[9];
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
};

// From src/Conversation/0x007CD3C0_EC_Cutscene_Actor_ActionJumpToPlace_OnBind.cpp
// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f) {
        this->Update(0.0f, 0.0f);
    }
}

// From src/Conversation/0x007D09C0_EC_Cutscene_Actor_HasHeadtrackingAction.cpp
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid) {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i) {
            if (actions[i]->type == 0x1c) hasHeadtrackingAction = true;
        }
        if (player->state == 3) headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}

// From src/Conversation/0x007D0A50_EC_Cutscene_Actor_HasRealignContAt.cpp
// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time) {
    unsigned int i = 0;
    for (;;) {
        if (i >= actions.size())
            return false;
        if (actions[i]->type == 0x1c) {
            Action* action = actions[i];
            if (reinterpret_cast<unsigned char*>(action)[0x31] &&
                action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}

// From src/Conversation/0x007D0B20_EC_Cutscene_Actor_StopActions.cpp
// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0; while (i < actions.size()) { actions[i]->Stop(); ++i; }
}

// From src/Conversation/0x007D4500_EC_Cutscene_Actor_ActionFrameBufferEffect_Update.cpp
// FUNCTION: 0x007D4500
void EC::Cutscene::Actor::ActionFrameBufferEffect::Update(float dt, float tLocal)
{
    if (effect == 0)
        return;
    if (addedToScreenList == 0) {
        ((Renderer::FrameBufferEffects*)&g_screenFrameBufferEffects)->Add(effect, 1);
        addedToScreenList = 1;
    }
    Actor* ac = actor;
    effect->SetEnabled(ac->master != 0 || ac->player->cameraActor == actor);

    unsigned i = 0;
    int off = 0;
    for (; i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin)); i++, off += 12) {
        KeyEl* valueKey = DefaultAt(i, off);
        float value = valueKey->def;
        if (KeyAtUncached(i, off)->curve != -1) {
            value = EvalCurve(KeyAt(i, off)->curve, tLocal);
        }
        KeyAt(i, off)->res->SetValue(value);
    }

    unsigned j = 0;
    int off2 = 0;
    for (; j < (paramBegin == 0 ? 0u : (unsigned)(paramEnd - paramBegin)); j++, off2 += 24) {
        ParamEl p = *ParamAt(j, off2);
        for (int k = 0; k < 4; k++) {
            int c = p.curves[k];
            if (c != -1)
                p.v[c] = EvalCurve(c, tLocal);
        }
        Math::VectorUA4f tmp(p.v);
        ((Math::VectorUA4f*)((char*)ParamAtTarget(j, off2)->target + 0x2c))->Math::VectorUA4f::VectorUA4f((const void*)&tmp);
    }

    if (timeResource != 0) {
        switch (timeResource->kind) {
        case 3: ((Renderer::FBFloat32Resource*)timeResource)->SetValue(tLocal); break;
        case 5: ((Renderer::FBFloat32Resource*)timeResource)->rangeMin = tLocal; break;
        }
    }
    float duration = stop - start;
    if (tLocal >= duration) {
        void* e = effect;
        g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
        addedToScreenList = 0;
    }
}

// From src/Conversation/0x007D7180_EC_Cutscene_Actor_CollectDependencies.cpp
// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(void* list)
{
    if (cameraTarget != -1) {
        Actor* a = player->FindActorById(cameraTarget);
        if (a != 0) {
            ((std::list<Actor*>*)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i) {
        actions[i]->CollectDependencies(list);
    }
}

// From src/Conversation/0x007D8920_EC_Cutscene_Actor_Reset.cpp
// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    field_0x164 = 0.0f;
    for (unsigned i = 0; i < clipRecords.size(); ++i) {
        RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);
    }
    clipRecords.Clear(false);
    if (usesPose) {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList.Clear(false);
    extendedList.Clear(false);
    for (unsigned k = 0; k < actions.size(); ++k) {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt* lk = GetLookAt();
    void* p = FindConversationParticipant();
    if (p == 0 && lk != 0) {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}

// From src/Conversation/0x007D8B00_EC_Cutscene_Actor_CollectStepTimes.cpp
// FUNCTION: 0x007D8B00
void EC::Cutscene::Actor::CollectStepTimes(float prev, float time, std::vector<float>& outTimes)
{
    const ContainsFloat contains = reinterpret_cast<ContainsFloat>(&VectorContains<float>);
    for (unsigned i = 0; i < actions.size(); ++i) {
        if (actions[i]->start >= prev && actions[i]->start <= time &&
            (_ReadWriteBarrier(), !contains(&outTimes, &actions[i]->start)))
            outTimes.push_back(actions[i]->start);

        if (actions[i]->stop >= prev && (_ReadWriteBarrier(), actions[i]->stop <= time) &&
            !contains(&outTimes, &actions[i]->stop))
            outTimes.push_back(actions[i]->stop);

        if (usesPose && transitionLength > 0.0f) {
            float t = transitionDelay + transitionLength;
            if (t >= prev && t <= time && !contains(&outTimes, &t))
                outTimes.push_back(t);
        }

        if (player->state == 5 && (unsigned char)actions[i]->WantsSubsteps()) {
            float t = (int)(prev * 30.0 + 0.5) / 30.0f;
            while (t < prev)
                t += g_secondsPerAnimationFrame;
            while (t < time) {
                if (!contains(&outTimes, &t))
                    outTimes.push_back(t);
                t += g_secondsPerAnimationFrame;
            }
        }
    }
}

// From src/Conversation/0x007D9270_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    ((ECBase::ECDynArray<void*>*)&shakeList)->DeleteAll(false);
}

// From src/Conversation/0x007D9760_EC_Cutscene_Actor_ActionSpeakLine_ActionSpeakLine.cpp
// FUNCTION: 0x007D9760
EC::Cutscene::Actor::ActionSpeakLine::~ActionSpeakLine()
{
    FacialAnimation::FacialAnimationPlayer* fap = actor->GetFacialAnimationPlayer();
    if (fap != 0) {
        fap->StopAnimation(false, actor->player->playedThrough == false);
        if (actor->player->skipped != false) {
            fap->CancelFadeOut();
        }
    }
    if (unk64 != 0) {
        if (actor->player->skipped == false) {
            unk64->PinProject(true);
            unk64 = 0;
        }
        else {
            unk64->FreeEvent();
            SoundEventInstance* s = unk64;
            if (s != 0) {
                delete s;
                unk64 = 0;
            }
        }
    }
    FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
    mgr->UnloadAnimSet(&unk28);
    if (actor->player->state == 3 && g_clientExoApp != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        gmc->ClearCutsceneSubtitle(unk70);
    }
    unk61 = 0;
    unk60 = 0;
}

// From src/Conversation/0x007DA1E0_EC_Cutscene_Actor_Advance.cpp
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

// From src/Conversation/0x007DC450_EC_Cutscene_Actor_ActionJumpToCamera_ActionJumpToCamera.cpp
// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void* reader, void* actor)
    : EC::Cutscene::Actor::Action((Gff4::StructReader*)reader, (EC::Cutscene::Actor*)actor)
{
    f50 = 0.0f;
    f54 = 0.0f;
    f58 = 0.0f;
    f60 = 0.0f;
    f64 = 0.0f;
    f68 = 0.0f;
    f6c = 1.0f;
    actor = &DAT_00adef14;
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    Tmp buf;
    void* fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(1);
    wchar_t* s = (wchar_t*)r->ReadStringPtr(fld, &actor);
    ((ECBase::ECString*)&name)->Assign(s);
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char*)&actor);
    f44 = b != 0;
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char*)&actor);
    f45 = b != 0;
    f70 = 60.0f;
    f46 = 0;

}
