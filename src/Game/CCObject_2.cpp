#include "CCArea.h"
#include "CCObject.h"
#include "AnimBase.h"
#include "GdaTables.h"
#include <xmmintrin.h>
#include "CClientExoApp.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#include "AnimationEvent.h"  // verified class header (tools/adopt.py)
#include "RootMotion.h"  // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "Math/Vector4f.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include "AIMaster.h"
#include "ClientAIMaster.h"

class CCArea;
class CRoom;

class EffectsSub {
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
    virtual void* GetAnimation();
};

class CCObjectInterface {
public:
    unsigned char IsNotDeathblowing();
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

// the object array's lookup; its class has no header yet
class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class VfxManager {
public:
    static VfxManager* Get();
    void StartCameraShake(int durationMs, float a, float b, float c, float d);
};

__declspec(noinline) int CCObject::GetPlayingAnimation() { return 0; }
__declspec(noinline) int CCObject::GetNextAnimation() { return 0; }

// out of line in the exe (0x0067D390)
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace SpellRimSlots {
void OnScriptEvent(void* event);
}

// No header declares the input singleton (Input::Get 0x00891C30, Input::IsDown 0x00892340).
class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
};

class CurrentAction {
public:
    short pad0;
    unsigned char commandType;
};

class CurrentActionQueue {
public:
    CurrentAction* current;
};

// The library's Commands::Start 0x0064A500 takes the AIMaster in ecx (jumps to its CSCommandHandler's slot 2):
// no header declares a class Commands.
class Commands {
public:
    int Start(void* a, void* b);  // 0x0064A500
};

class Journal {
public:
    void AddPlotGiver(unsigned int objectId);
    void RemovePlotGiver(int objectId);
};

// From src/Game/0x00695150_CCObject_IsInChunkedArea.cpp
// FUNCTION: 0x00695150
unsigned char CCObject::IsInChunkedArea()
{
    CCArea* area = GetArea();
    if (area != 0) {
        return area->IsChunkedLayout();
    }
    return 0;
}

// From src/Game/0x00695180_CCObject_Area.cpp
// FUNCTION: 0x00695180
CCArea* CCObject::Area()
{
    CCArea* area = GetArea();
    if (area != 0) {
        // CGameObject slot 2: the object as an area (CCArea's is the folded return-this 0x0079AF30)
        return (CCArea*)static_cast<CGameObject*>(area)->vf08();
    }
    return 0;
}

// From src/Game/0x00695390_CCObject_IsAnimationLooping.cpp
// FUNCTION: 0x00695390
unsigned char CCObject::IsAnimationLooping(int animId)
{
    AnimBase* a = (AnimBase*)GetAnimation();
    if (a != 0)
        return a->IsAnimationLooping(animId);
    return GdaTables::AnimTypeHasFlag(animId, 1) == 1;
}

// From src/Game/0x006953C0_CCObject_IsNotDeathblowing.cpp
// FUNCTION: 0x006953C0
unsigned char CCObjectInterface::IsNotDeathblowing()
{
    CCObject* obj = reinterpret_cast<CCObject*>(reinterpret_cast<char*>(this) - 0x70);
    return obj->GetCurrentCommandType() != 0x26;
}

// From src/Game/0x006954C0_CCObject_RefreshGroundCache.cpp
// FUNCTION: 0x006954C0
void CCObject::RefreshGroundCache()
{
    if (!groundCacheValid) {
        Vec4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        _mm_store_ps((float*)&groundVector, _mm_load_ps((float*)&v));
        groundHeight = position.z;
        CCArea* area = GetArea();
        if (area != 0) {
            float h = area->GroundHeight(&position, 0, &groundVector);
            groundHeight = h;
            groundCacheValid = 1;
        }
    }
}

// From src/Game/0x006956D0_CCObject_SetNextAnimation.cpp
// FUNCTION: 0x006956D0
void CCObject::SetNextAnimation(int animId)
{
    if (IsAnimationLooping(animId))
    {
        void* a = GetAnimation();
        if (a != 0)
            ((int*)a)[0x140 / 4] = animId;
    }
}

// From src/Game/0x00695970_CCObject_OnAnimationPlayed.cpp
// FUNCTION: 0x00695970
void CCObject::OnAnimationPlayed()
{
    unk250 = 0;
}

// From src/Game/0x00695CD0_CCObject_GetArea.cpp
// FUNCTION: 0x00695CD0
CCArea* CCObject::GetArea()
{
    CGameObject* obj = 0;
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    if (arr != 0) {
        arr->GetGameObject(areaId, &obj);
        if (obj != 0) {
            return (CCArea*)obj->vf08();
        }
    }
    return 0;
}

// From src/Game/0x00695D70_CCObject_UpdateRoom.cpp
// FUNCTION: 0x00695D70
void CCObject::UpdateRoom()
{
    CRoom* room = 0;
    CCArea* area = GetArea();
    if (area != 0) {
        Math::Vector4f off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = GetHeight(0);
        Math::Vector4f p;
        p.v = _mm_add_ps(position.v, off.v);
        room = (CRoom*)area->RoomAt(&p);
    }
    SetRoom(room);
}

// From src/Game/0x00695FE0_CCObject_ApplyCameraShake.cpp
// FUNCTION: 0x00695FE0
void CCObject::ApplyCameraShake(void* effect)
{
    CDataArrays* e = (CDataArrays*)effect;
    int durationMs = *(int*)((char*)effect + 0x2c);
    float a = e->GetFloat(0);
    float b = e->GetFloat(1);
    float c = e->GetFloat(2);
    float d = e->GetFloat(3);
    VfxManager::Get()->StartCameraShake(durationMs, a, b, c, d);
}

// From src/Game/0x006964D0_CCObject_ReplayEffectAnimation.cpp
// FUNCTION: 0x006964D0
void CCObject::ReplayEffectAnimation(unsigned char playPause)
{
    unsigned int animId = GetTopEffectAnimation();
    if (animId != 0) {
        unsigned char looping = IsAnimationLooping(animId);
        for (int i = 5; looping == 0 && i > 0; --i) {
            animId = GdaTables::GetAnimTransitionTo(animId);
            looping = IsAnimationLooping(animId);
        }
        if (animId != 0 && IsAnimationLooping(animId) != 0) {
            Play(animId, 1.0f, -1.0f, 1);
            SetNextAnimation(animId);
        }
        return;
    }
    if (playPause != 0) {
        Play(1, 1.0f, -1.0f, 1);
        SetNextAnimation(1);
    }
}

// From src/Game/0x00696C50_CCObject_OnAnimEventAnimationDone.cpp
// FUNCTION: 0x00696C50
unsigned char CCObject::OnAnimEventAnimationDone(void* eventRecord)
{
    void* rec = eventRecord;
    int animId = ((AnimationEvent*)rec)->GetAnimationId();
    if (IsAnimationLooping(animId) == 1) {
        return 1;
    }
    AnimBase* ab = animBase;
    if (ab->GetAnimationState(animId) == 1) {
        goto fade;
    }
    if (ab->GetAnimationState(animId) == 2) {
        goto fade;
    }
    if (animId == GetPlayingAnimation()) {
        if (deactivationPending != 0) {
            SetActive(0);
        } else {
            Play(GetNextAnimation(), 1.0f, 3.0f, 0);
        }
        animBase->rootMotion.endTimeMs = 0;
        RootMotion* rm = &animBase->rootMotion;
        rm->hasTargetPosition = 0;
        rm->hasTargetYaw = 0;
        rm->runWithoutClip = 0;
    }
    return 1;
fade:
    return FadeOutFinishedAnimation(rec);
}

// From src/Game/0x00696F90_CCObject_SetLocation.cpp
// FUNCTION: 0x00696F90
void CCObject::SetLocation(CCArea* area, void* position, int flag)
{
    CCArea* cur = Area();
    int removed = 0;
    if (cur == 0 || cur != area || flag == 1) {
        removed = 1;
        RemoveFromArea();
    }
    if (area != 0) {
        SetPosition((const Math::Vector4f*)position, true);
        if (removed == 1) {
            areaId = area->CGameObject_data.Get();
            if (flag == removed)
                area->AddObject(CGameObject_data.Get(), 0);
            else
                area->AddObject(CGameObject_data.Get(), 1);
            if ((unsigned char)IsActive() && visible != 0)
                AddToScene(area->scene);
        }
        area->AddObjectToTeam(this, teamId);
        UpdateAILevel();
        ApplyAllEffects(0);
    }
}

// From src/Game/0x00697060_CCObject_RemoveFromArea.cpp
// FUNCTION: 0x00697060
void CCObject::RemoveFromArea()
{
    CCArea* area = Area();
    if (area != 0) {
        areaId = -1;
        area->RemoveObjectFromTeam(this, teamId);
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
        ResetVisualState();
        UpdateAILevel();
    }
}

// From src/Game/0x00697930_CCObject_UpdateControlledRoom.cpp
// FUNCTION: 0x00697930
void CCObject::UpdateControlledRoom()
{
    int a = CGameObject_data.Get();
    int id = g_clientExoApp->GetControlledCreatureId();
    if (a == id) {
        CCArea* area = Area();
        if (area != 0) {
            area->SetFocusObject(room);
        }
    }
}

// From src/Game/0x00697AE0_CCObject_OnPositionChanged.cpp
// FUNCTION: 0x00697AE0
void CCObject::OnPositionChanged(void* newPosition, int flag)
{
    MoveLinkedObjects();
    if (animBase != 0) {
        animBase->SetPosition(&this->position);
    }
    CCArea* area = Area();
    if (area != 0) {
        area->ResortObjectByX(this);
    }
    worldPositionX.Set(this->position.x);
    worldPositionY.Set(this->position.y);
}

// From src/Game/0x006985F0_CCObject_DeliverEventScript.cpp
// FUNCTION: 0x006985F0
void CCObject::DeliverEventScript(CScriptEvent*& ev, ECBase::ECString* name)
{
    if (!ev)
        return;
    {
        CScriptEvent* tmp = 0;

        int eventType = ev->type;
        int enabled = IsEventEnabled(eventType);
        CScriptEvent* checked = ev;
        if (!enabled) {
            if (checked) { delete checked; ev = 0; }
            return;
        }
        if (name->size() == 0) {
            if (ev) { delete ev; ev = 0; }
            return;
        }
        {
            CScriptEvent* oldCur = currentScriptEvent;
            currentScriptEvent = ev;
            CScriptEvent* current = ev;
            int target = current->target;
            if (target == -1)
                current->target = CGameObject_data.Get();
            SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& objectId = CGameObject_data;
            int type = ev->type;
            int id = objectId.Get();
            g_pVirtualMachine->RunScript(name, id, 1, type);
            SpellRimSlots::OnScriptEvent(ev);
            int listenerType = ev->type;
            void* entry = FindEventEntry(listenerType);
            if (entry != 0) {
                ECBase::ECDynArray<unsigned int>* vec = (ECBase::ECDynArray<unsigned int>*)((char*)entry + 4);
                if (vec != 0) {
                    unsigned int i = 0;
                    if (i < (unsigned int)vec->size()) {
                        do {
                            CClientExoApp* app = g_clientExoApp;
                            CGameObject* obj = app->GetGameObjectById(
                                *(int*)vec->At(i));
                            if (obj != 0 && IsEventEnabled(0x15) == 1) {
                                tmp = new CScriptEvent();
                                tmp->type = 0x15;
                                tmp->creator = CGameObject_data.Get();
                                if (obj->vf18() != 0) {
                                    CCObject* o = (CCObject*)obj->vf18();
                                    o->redirectedEvent = ev;
                                    o->RunEventScript(tmp);
                                    o->redirectedEvent = 0;
                                } else if (obj->typeId == 4) {
                                    CCArea* a = (CCArea*)obj->vf08();
                                    a->redirectedEvent = ev;
                                    a->RunAreaEventScript(tmp);
                                    a->redirectedEvent = 0;
                                } else if (obj->typeId == 3) {
                                    CCModule* m = (CCModule*)obj->vf1C();
                                    m->redirectedEvent = ev;
                                    m->RunEventScripts(tmp);
                                    m->redirectedEvent = 0;
                                }
                            }
                            ++i;
                        } while (i < (unsigned int)vec->size());
                    }
                }
            }
            if (ev) {
                delete ev;
                ev = 0;
            }
            currentScriptEvent = oldCur;
        }
    }
}

// From src/Game/0x00698850_CCObject_RaiseEnterOrExitEvent.cpp
// FUNCTION: 0x00698850
void CCObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow)
{
    CCArea* area = GetArea();
    if (area == 0 || area->loadedFromSave == 0)
    {
        unsigned int obj = CGameObject_data.Get();
        int key = enter ? 8 : 9;
        if (IsEventEnabled(key) == 1)
        {
            CScriptEvent* ev = new CScriptEvent();
            ev->type = key;
            ev->creator = a;
            ev->target = b;
            ev->SetInteger(0, (int)otherObject);
            ev->SetObject(0, obj);
            if (!runNow)
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, b, obj, 10, (int)ev);
            else
                EventHandler(10, b, ev, 0, 0);
        }
    }
}

// From src/Game/0x0069A920_CCObject_AppendModelObjects.cpp
// FUNCTION: 0x0069A920
void CCObject::AppendModelObjects(std::vector<unsigned int>* outVector)
{
    if (CCObject::GetModelObject())
    {
        unsigned int id = (unsigned int)CCObject::GetModelObject();
        outVector->push_back(id);
    }
}

// From src/Game/0x0069A950_CCObject_SetVisible.cpp
// FUNCTION: 0x0069A950
void CCObject::SetVisible(bool show)
{
    if (visible == (unsigned char)show) {
        return;
    }
    int mode = g_clientExoApp->GetGameMode();
    bool immediate;
    if (mode == 0 || mode == 1) {
        immediate = true;
    } else {
        immediate = false;
    }
    visible = (unsigned char)show;
    if (show) {
        if (registeredInWorld == 0) {
            g_clientExoApp->clientAIMaster->AddObject(this);
            registeredInWorld = 1;
        }
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            AddToScene(area->scene);
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(CGameObject_data.Get())) {
                ApplyAllEffects(0);
            }
            if (immediate) {
                SetVisibilityTarget(1);
            } else {
                SetVisibilityImmediate(1);
            }
        }
    } else {
        if (immediate) {
            SetVisibilityTarget(0);
        } else {
            SetVisibilityImmediate(0);
            if (registeredInWorld != 0) {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        }
    }
    UpdateFade();
    UpdatePlotMarker();
    bool first = Input::Get()->IsDown(0x2d);
    bool second = Input::Get()->IsDown(0x2d);
    UpdateInteractionMarker(first, second);
    ApplyShownInRoomFlag();
}

// From src/Game/0x0073C600_CCObject_GetCurrentCommandType.cpp
// FUNCTION: 0x0073C600
int CCObject::GetCurrentCommandType()
{
    CurrentAction* cur = currentActionQueue->current;
    if (cur != 0) {
        return cur->commandType;
    }
    return 0;
}

// From src/Game/0x0073C7D0_CCObject_StartNextCommand.cpp
// FUNCTION: 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (!commandQueue.empty()) {
        Command* cmd = commandQueue.PopFront();
        if (cmd != 0) {
            Commands* m = (Commands*)g_clientExoApp->aiMaster;
            if (m != 0) {
                m->Start(this, cmd);
            }
        }
    }
}

// From src/Game/0x0074E6A0_CCObject_SetPlotGiver.cpp
// FUNCTION: 0x0074E6A0
void CCObject::SetPlotGiver(bool flag)
{
    if (flag != isPlotGiver) {
        isPlotGiver = flag;
        Journal* journal = g_clientExoApp->GetJournal();
        if (journal != 0) {
            unsigned int id = CGameObject_data.Get();
            if (flag) {
                journal->AddPlotGiver(id);
                UpdatePlotMarker();
                return;
            }
            journal->RemovePlotGiver(id);
        }
        UpdatePlotMarker();
    }
}
