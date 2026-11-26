#include "EC/Cutscene/Actor.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include "CAppearance.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "Quaternion.h" // verified class header (tools/adopt.py)
#include "CutscenePlayer.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNodePointLight.h" // verified class header (tools/adopt.py)

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

namespace EC
{
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace EC
{
}

namespace EC
{
namespace Cutscene
{
    class Actor;
}
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace EC
{
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class AnimBase;

namespace EC
{
namespace Cutscene
{
    class Entity
    {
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
        virtual AnimBase* GetEntityFromSlot60();
    };

}
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace EC
{
}

// From src/Conversation/0x007CE600_EC_Cutscene_Actor_ResetModelAnimation.cpp
// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            CCCreature* c = GetMappedCreature();
            if (c != 0) {
                c->GetAnimation()->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0) {
        model->AsAnimatable()->ResetHeadBaseNodeToRest();
        return;
    }
    if (assembledEntity != 0) {
        assembledEntity->ForwardAnimatable9C();
    }
}

// From src/Conversation/0x007DDA00_EC_Cutscene_Actor_AddOverlayTree.cpp
// FUNCTION: 0x007DDA00
void EC::Cutscene::Actor::AddOverlayTree()
{
    std::wstring name;
    if (g_rules->GetString(2, appearanceType, 0x4375dac6, &name))
        AddAnimationTree(&name);
}

// From src/Conversation/0x007CD140_EC_Cutscene_Actor_SetMappedObject.cpp
// FUNCTION: 0x007CD140
void EC::Cutscene::Actor::SetMappedObject(unsigned int objectId)
{
    mappedCreatureId = objectId;
    modelNotOwned = true;
}

// From src/Conversation/0x007CD1C0_EC_Cutscene_Actor_ClearUnmaskedSlots.cpp
// FUNCTION: 0x007CD1C0
void EC::Cutscene::Actor::ClearUnmaskedSlots(void* appearance)
{
    CAppearance* a = (CAppearance*)appearance;
    if ((inventoryMask & 1) == 0)
        a->ClearInventorySlot(0, 0);
    if ((inventoryMask & 2) == 0) {
        a->ClearInventorySlot(1, 0);
        a->ClearInventorySlot(2, 0);
    }
    if ((inventoryMask & 4) == 0)
        a->ClearInventorySlot(4, 0);
    if ((inventoryMask & 8) == 0)
        a->ClearInventorySlot(5, 0);
    if ((inventoryMask & 0x10) == 0)
        a->ClearInventorySlot(6, 0);
    if ((inventoryMask & 0x20) == 0)
        a->ClearInventorySlot(7, 0);
}

// From src/Conversation/0x007CE410_EC_Cutscene_Actor_ResetModel.cpp
// FUNCTION: 0x007CE410
void EC::Cutscene::Actor::ResetModel()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                void* sub = (char*)creature + 0x70;
                void* obj = ((void*(__thiscall*)(void*))(*(void***)sub)[24])(sub);
                ((void(__thiscall*)(void*))(*(void***)obj)[32])(obj);
                return;
            }
        }
    } else {
        if (model != 0) {
            ((void(__thiscall*)(void*, int))(*(void***)model)[39])(model, 0x20);
            ((void(__thiscall*)(void*, int))(*(void***)model)[76])(model, 1);
        } else if (assembledEntity != 0) {
            ((void(__thiscall*)(void*))(*(void***)assembledEntity)[32])(assembledEntity);
            return;
        }
    }
}

// From src/Conversation/0x007CE490_EC_Cutscene_Actor_UpdatePoseTransition.cpp
// FUNCTION: 0x007CE490
void EC::Cutscene::Actor::UpdatePoseTransition()
{
    transitionClip.Assign(L"");
    void* p = FindConversationParticipant();
    if (p != 0) {
        int* q = (int*)p;
        if (q[2] != -1) {
            previousPose = q[2];
        }
        q[2] = pose;
        poseTimeIn = *(float*)((char*)p + 0xc);
        q[4] = ambientAnimPattern;
    }
    if (!followerRuleApplied) {
        transitionLength = 0.0f;
        int iVar1 = previousPose;
        if (iVar1 == -1) {
            transitionDelay = 0.0f;
        }
        if (pose == iVar1 || iVar1 == -1) {
            transitionDelay = 0.0f;
        } else {
            ECBase::ECString::Format(&previousPoseClip, L"pose_%d", iVar1);
            ECBase::ECString::Format(&transitionClip, L"transition_%d_%d", previousPose, pose);
            if (p != 0) {
                *(float*)((char*)p + 0xc) = 0.0f;
                return;
            }
        }
    }
}

// From src/Conversation/0x007CE5A0_EC_Cutscene_Actor_GetAppearanceRecord.cpp
// FUNCTION: 0x007CE5A0
void* EC::Cutscene::Actor::GetAppearanceRecord()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                return *(void**)((char*)creature + 0x7b0);
            }
        }
    } else if (assembledEntity != 0) {
        return &appearance;
    }
    return 0;
}

// From src/Conversation/0x007CE5E0_EC_Cutscene_Actor_GetHeight.cpp
// FUNCTION: 0x007CE5E0
float EC::Cutscene::Actor::GetHeight()
{
    void* rec = GetAppearanceRecord();
    if (rec != 0) {
        return *(float*)((char*)rec + 0x64);
    }
    return 1.75f;
}

// From src/Conversation/0x007CF410_EC_Cutscene_Actor_GetEntity.cpp
// FUNCTION: 0x007CF410
AnimBase* EC::Cutscene::Actor::GetEntity()
{
    AnimBase* result = 0;
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* m = GetMappedCreature();
            if (m != 0)
                result = ((Entity*)((char*)m + 0x70))->GetEntityFromSlot60();
        }
    } else if (assembledEntity != 0) {
        result = assembledEntity;
    }
    return result;
}

// From src/Conversation/0x007D0640_EC_Cutscene_Actor_GetModelHandle.cpp
// FUNCTION: 0x007D0640
void* EC::Cutscene::Actor::GetModelHandle()
{
    void* entity = GetEntity();
    if (entity != 0) {
        return *(void**)(*(int*)((char*)entity + 0x18) + 4);
    }
    return model;
}

// From src/Conversation/0x007D0660_EC_Cutscene_Actor_SetStagePlace.cpp
// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Math::Vector4f* localPosition, int flag)
{
    CutscenePlayer* p = player;
    Math::Vector4f tmp;
    Math::Vector4f* r = (Math::Vector4f*)Quaternion::RotateVector(
        (Vector3*)&tmp, &p->stageOrientation, (const Vector3*)localPosition);
    Math::Vector4f out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}

// From src/Conversation/0x007D0C00_EC_Cutscene_Actor_SetLightColor.cpp
// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float* rgba)
{
    ECBase::ECDynArray<GraphicsStructures::ILight*>* c
        = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (c != 0) {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i) {
            GraphicsStructures::ILight* p = *c->GetOrDefault(i);
            // The caller consumes the integer returned in EAX by ILight slot 0x10.
            typedef int(__thiscall * LightKind)(GraphicsStructures::ILight*);
            if ((*reinterpret_cast<LightKind**>(p))[4](p) == 1)
                ((GraphicsStructures::ObjectNodePointLight*)((char*)p - 0x180))->SetColor(rgba);
        }
    }
}

// From src/Conversation/0x007D0C80_EC_Cutscene_Actor_SetLightIntensity.cpp
// FUNCTION: 0x007D0C80
void EC::Cutscene::Actor::SetLightIntensity(float intensity)
{
    ECBase::ECDynArray<GraphicsStructures::ILight*>* c
        = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (c != 0) {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i) {
            GraphicsStructures::ILight* p = *c->GetOrDefault(i);
            // ILight::vf10 (slot 4) returns a kind code here; its verified declaration is void.
            if (reinterpret_cast<int(__thiscall*)(GraphicsStructures::ILight*)>((*reinterpret_cast<void***>(p))[4])(p)
                == 1)
                ((GraphicsStructures::ObjectNodePointLight*)((char*)p - 0x180))->SetIntensity(intensity);
        }
    }
}
