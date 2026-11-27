#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "EC/Cutscene/Actor/ActionJumpToCamera.h"
#include "EC/Cutscene/Actor/ActionJumpToPlace.h"
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "EC/Cutscene/Actor/ActionShake.h"
#include "AnimBase.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "LookAt.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FrameBufferEffects.h"
#include "Stub.h"
#include "dao_vc8_intrin.h"
#include <algorithm>
#include <list>
#include <vector>

extern double g_secondsPerAnimationFrame;
extern unsigned short DAT_00adef14;

template<> void std::list<EC::Cutscene::Actor*>::push_back(EC::Cutscene::Actor* const&);
template<> std::vector<float>::iterator std::vector<float>::insert(iterator, const float&);

typedef EC::Cutscene::Actor::ClipRecord ClipRecord;
template<> ClipRecord* std::_Find(ClipRecord*, ClipRecord*, const ClipRecord&);

namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>* records, void*, const T* value);
template<class T> int __fastcall VectorIndexOf(std::vector<T>* records, void*, const T& value);
} }

// From src/Conversation/0x007CD160_EC_Cutscene_Actor_ForceModelLevel.cpp
// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase* modelHolder)
{
    if (modelHolder != 0) {
        Stub::NoOp(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        Stub::NoOp(9);
    }
}

// From src/Conversation/0x007CD360_EC_Cutscene_Actor_ActionPlayAnimation_ResetAppliedGad.cpp
// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    __declspec(align(16)) Math::Vector4f zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad = *(__m128*)&zero;
    const Math::VectorUA4f* u = Math::VectorUA4f::UnitW();
    unkA0 = u->x;
    unkA4 = u->y;
    unkA8 = u->z;
    unkAC = u->w;
}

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
            ActionHeadtracking* action = static_cast<ActionHeadtracking*>(actions[i]);
            if (action->field_0x31 &&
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

// From src/Conversation/0x007D3830_EC_Cutscene_VectorContains.cpp
// FUNCTION: 0x007D3830
template<> int __fastcall EC::Cutscene::VectorContains<float>(std::vector<float>* v, void*, const float* value)
{
    return std::find(v->begin(), v->end(), *value) != v->end();
}

// From src/Conversation/0x007D3910_EC_Cutscene_VectorIndexOf.cpp
// FUNCTION: 0x007D3910
template<> int __fastcall EC::Cutscene::VectorIndexOf<EC::Cutscene::Actor::ClipRecord>(
    std::vector<EC::Cutscene::Actor::ClipRecord>* records, void*, const EC::Cutscene::Actor::ClipRecord& record)
{
    std::vector<Actor::ClipRecord>::iterator it = std::find(records->begin(), records->end(), record);
    if (it == records->end())
        return -1;
    return static_cast<int>(it - records->begin());
}

// From src/Conversation/0x007D4800_EC_Cutscene_Actor_ActionFrameBufferEffect_Reset.cpp
// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    Renderer::FrameBufferEffect* entry = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(entry);
    addedToScreenList = 0;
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

// From src/Conversation/0x007D7640_EC_Cutscene_Actor_FollowerAniHackEntry_FollowerAniHackEntry.cpp
// FUNCTION: 0x007D7640
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry& src) : name(src.name), list0(src.list0), list1(src.list1) {
}

// From src/Conversation/0x007D8920_EC_Cutscene_Actor_Reset.cpp
// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    unk164 = 0.0f;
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
    // This specialization takes the vector in ECX and the value on the stack.
    typedef bool (__thiscall *ContainsFloat)(std::vector<float>*, const float*);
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
    noiseTables.DeleteAll(false);
}

// From src/Conversation/0x007DC450_EC_Cutscene_Actor_ActionJumpToCamera_ActionJumpToCamera.cpp
// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void* reader, void* actor)
    : EC::Cutscene::Actor::Action((Gff4::StructReader*)reader, (EC::Cutscene::Actor*)actor)
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    actor = &DAT_00adef14;
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    Gff4::TemplateView buf;
    void* fld = ((Gff4::TemplateView*)r->GetTemplateView(&buf))->FindFieldById(1);
    wchar_t* s = (wchar_t*)r->ReadStringPtr(fld, &actor);
    name.Assign(s);
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(&buf))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char*)&actor);
    flag44 = b != 0;
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(&buf))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char*)&actor);
    flag45 = b != 0;
    fov = 60.0f;
    flag46 = 0;

}

// From src/Conversation/0x007DE970_EC_Cutscene_Actor_SetModel.cpp
// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject* newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned) {
        Graphics::ISceneInstance* s = player->scene;
        if (s != 0) {
            s->RemoveObject(model, false);
        }
        if (model != 0) {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0) {
        CCCreature* mc = GetMappedCreature();
        if (mc != 0) {
            mc->ResetVisualState();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned) {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0) {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree[0]);
    ECBase::ECDynArray<GraphicsStructures::ILight*>* lv = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (lv != 0) {
        unsigned i;
        unsigned count = lv->size();
        i = 0;
        if (i < count) do {
            (*lv)[i]->MarkPriority();
            ++i;
        } while (i < count);
    }
}
