// ConversationScene.cpp: the original translation unit 0x007F2460..0x007F2FF0
// (proven separate from CConversation.cpp 0x007EED30..0x007F2460: CConversation.cpp's
// LineSpeaker 0x007F0210 and ReleaseParticipant 0x007F0790 call ResolveObjectTag 0x007F2D80
// and ReleaseObjectFromSceneByObjectId 0x007F2D50 without a cycle).

#include "PCH/GamePCH.h"
#include "VC8StringOperations.h"
#include "ECBase/ECDynArray.h"
#include "Conversation.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CAppearance.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "LookAt.h"
#include "MovementController.h"
#include "ObjectTimer.h"
#include "SEffectsHolder.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "SoundManager.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include <intrin.h>
#include "Game/ScriptConstants.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Quaternion.h"

static __forceinline int GetLocalIntHelper(ScriptVariableTable *sb, unsigned int index)
{
    int key[2] = {0, (int)index};
    return sb->ForScript_GetLocalInt((const ScriptVariableKey *)key);
}

static __forceinline SmartData::Attribute<unsigned int, ObjectIDMemberLookup> *GetPartyLeader(CCParty *party)
{
    return &party->leader;
}

// From src/Conversation/0x007F2460_Conversation_BindObjectForScene.cpp
// FUNCTION: 0x007F2460
void Conversation::BindObjectForScene(CCObject *object)
{
    if (object != 0)
    {
        object->SetActive(1);
        object->SetVisible(true);
        object->SaveLodState();
        CCCreature *creature = object->GetCreature();
        CCObject *other = object->AsPlaceable();
        if (creature != 0)
        {
            CClientExoApp *app = g_clientExoApp;
            if (app != 0)
            {
                CCModule *module = app->GetModule();
                if (module != 0)
                {
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_CREATURE_ENTERS_DIALOGUE;
                    ev->creator = creature->CGameObject_data.Get();
                    ev->SetObject(0, creature->CGameObject_data.Get());
                    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> *ma = &module->CGameObject_data;
                    ev->target = ma->Get();
                    unsigned int b = ma->Get();
                    unsigned int c = creature->CGameObject_data.Get();
                    AIMaster *ai = app->aiMaster;
                    ai->DeliverNow(c, b, 10, ev);
                }
            }
            creature->movementController.HardStop();
            creature->movementController.enabled = false;
            creature->GetLookAt()->ResetToNeutral();
            creature->GetLookAt()->ClearEyeOffsetRotation();
            creature->GetLookAt()->enabled = 0;
            creature->DestroyPhysicsController();
            creature->ForScript_ClearAllCommands(true, false);
            AnimBase *anim = creature->GetAnimation();
            if (anim != 0)
            {
                anim->StopAll();
            }
            creature->StopAllSounds();
            __declspec(align(16)) CAppearance saved;
            {
                CAppearance *ap = creature->appearance;
                saved.CopyFrom(ap);
            }
            creature->HandleEquipAnimationEvent(5);
            creature->HandleEquipAnimationEvent(6);
            creature->SetCombatTrees(0);
            {
                CAppearance *ap = creature->appearance;
                if (saved.IsDifferentFrom(ap))
                {
                    CAppearance *ap2 = creature->appearance;
                    creature->SetAppearance(ap2, false, true, false);
                }
            }
            creature->SnapshotAppearance();
        }
        if (other != 0)
        {
            Graphics::IBaseObject *m = (Graphics::IBaseObject *)other->CCObject::GetCurrentModel();
            Graphics::IAnimatable *n = m->AsAnimatable();
            n->RemoveAllAnimationTrees();
            other->ForScript_ClearAllCommands(true, false);
        }
    }
}

// From src/Conversation/0x007F26F0_Conversation_SendAmbientContinue.cpp
// FUNCTION: 0x007F26F0
void __cdecl Conversation::SendAmbientContinue(CCCreature *creature)
{
    CScriptEvent *ev = 0;
    if (creature != 0)
    {
        CClientExoApp *app = g_clientExoApp;
        if (app != 0)
        {
            AIMaster *ai = app->aiMaster;
            if (ai != 0)
            {
                ev = new CScriptEvent();
                SmartData::Attribute<unsigned int> *attr = &creature->CGameObject_data;
                ev->type = 0x402;
                ev->creator = attr->Get();
                ev->SetObject(0, attr->Get());
                ev->target = attr->Get();
                ai->DeliverNow(attr->Get(), attr->Get(), 10, ev);
                creature->Update();
            }
        }
    }
}

// From
// src/Conversation/0x007F27D0_Conversation_BindObjectForSceneByObjectId.cpp
// FUNCTION: 0x007F27D0
void Conversation::BindObjectForSceneByObjectId(unsigned int objectId)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        CCObject *r = obj->AsObject();
        if (r != 0)
        {
            BindObjectForScene(r);
        }
    }
}

// From src/Conversation/0x007F2800_Conversation_ReleaseObjectFromScene.cpp
// FUNCTION: 0x007F2800
void __cdecl Conversation::ReleaseObjectFromScene(CCObject *param_1)
{
    if (param_1 == 0)
        return;
    param_1->RestoreLodState();
    CCCreature *creature = param_1->GetCreature();
    CCPlaceable *placeable = param_1->AsPlaceable();
    if (creature == 0 && placeable == 0)
        return;
    AnimBase *anim = static_cast<SEffectsHolder *>(param_1)->GetAnimation();
    if (anim != 0)
    {
        if (creature != 0)
        {
            creature->RebuildAppearanceFromEquipment();
            if (g_clientExoApp->GetControlledCreatureArea() != 0)
            {
                int inPool = g_clientExoApp->GetParty()->IsInPartyPool(creature->CGameObject_data.Get());
                Math::Vector4f pos;
                if (inPool)
                {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.0f;
                    CClientExoApp *app = g_clientExoApp;
                    int r = app->GetControlledCreatureArea()->GetSafeLocation(
                        &creature->position, 20.0f, creature->Movement(), 1, &pos, true, 0, 0.0f);
                    if (r == 1)
                        creature->SetPosition(&pos, false);
                }
                else
                {
                    pos.x = creature->position.x;
                    pos.y = creature->position.y;
                    pos.z = creature->position.z;
                    creature->SnapToGround(&pos.x);
                    creature->SetPosition(&pos, false);
                }
            }
            if (&param_1->scriptVariables != 0)
            {
                CCParty *party = g_clientExoApp->GetParty();
                int bits = GetLocalIntHelper(&param_1->scriptVariables, 1);
                bool sendIt = false;
                if (bits & 1)
                {
                    if (party == 0 || !party->IsInPartyPool(creature->CGameObject_data.Get()))
                        sendIt = true;
                }
                if (sendIt)
                {
                    SendAmbientContinue(creature);
                }
                else
                {
                    anim->SetCurrentAnimation(
                        1, 1.0f, 2.5f, 0.0f,
                        const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"")),
                        const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"")), true);
                }
                anim->ReapplyCurrentAnimation();
                AnimBase *ab = static_cast<SEffectsHolder *>(creature)->GetAnimation();
                ab->SetModelVisibleFlag();
                Graphics::IAnimatable *mp =
                    ((Graphics::IBaseObject *)creature->CCObject::GetCurrentModel())->AsAnimatable();
                mp->UpdateAnimationNow();
            }
        }
        anim->SetPosition(&param_1->position);
        anim->SetFacingFromDirection((Vector3 *)&param_1->orientation, true);
    }
    if (creature != 0)
    {
        creature->movementController.enabled = true;
        creature->movementController.HardStop();
        creature->GetLookAt()->ResetToNeutral();
        creature->GetLookAt()->ClearEyeOffsetRotation();
        LookAt *l = creature->GetLookAt();
        l->enabled = 1;
        creature->GetLookAt()->SetTurnSpeedMultiplier(1.0f);
        creature->ResumeLookAt();
        creature->CreatePhysicsController(-1.0f, -1.0f);
        creature->objectTimer->Update();
        bool playPause = creature->ApplySpawnDead();
        creature->ReplayEffectAnimation(playPause);
        creature->UpdateLightSubsetIndex();
    }
    if (placeable != 0)
    {
        AnimBase *ab = static_cast<SEffectsHolder *>(placeable)->GetAnimation();
        ab->StopAll();
        placeable->objectTimer->Update();
        placeable->SnapToCurrentState();
    }
}

// From src/Conversation/0x007F2B70_Conversation_BuildVoiceOverName.cpp
// FUNCTION: 0x007F2B70
void Conversation::BuildVoiceOverName(int lineStrref, const ECBase::ECString &bankName, ECBase::ECString *outEventPath,
                                      ECBase::ECString *outLineName)
{
    ECBase::ECString base;
    ECBase::ECString::Format(&base, L"%ls/VO/%ld", bankName.c_str(), lineStrref);

    CCCreature *creature;
    bool female = g_clientExoApp &&
                  (creature = g_clientExoApp->GetCreatureById(GetPartyLeader(g_clientExoApp->GetParty())->Get())) &&
                  creature->GetGender() == ScriptConst::GENDER_FEMALE &&
                  SoundManager::Get()->EventExists(
                      const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(base + L"_f")));

    const wchar_t *suffix = female ? L"_f" : L"_m";
    if (outEventPath)
        *outEventPath = base + suffix;
    if (outLineName)
        *outLineName = ECBase::ECString((unsigned long)lineStrref, (const wchar_t *)0) + suffix;
}

// From
// src/Conversation/0x007F2D50_Conversation_ReleaseObjectFromSceneByObjectId.cpp
// FUNCTION: 0x007F2D50
void Conversation::ReleaseObjectFromSceneByObjectId(int objectId)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        CCObject *r = obj->AsObject();
        if (r != 0)
        {
            ReleaseObjectFromScene(r);
            return;
        }
    }
}

// From src/Conversation/0x007F2D80_Conversation_ResolveObjectTag.cpp
// FUNCTION: 0x007F2D80
int __cdecl Conversation::ResolveObjectTag(ECBase::ECString *tag, int ownerId, int includeInactive, int index,
                                           unsigned char *foundFlag)
{
    if (tag->operator==(L"OWNER"))
        return ownerId;
    if (tag->operator==(L"PLAYER"))
    {
        CCParty *party = g_clientExoApp->GetParty();
        return party->leader.Get();
    }
    unsigned length = tag->length();
    _ReadBarrier();
    if (length > 9 && tag->StartsWith(L"HENCH", 5))
    {
        CCParty *party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> list(party->activePartyIds);
        if (tag->GetAt(5) == L':')
        {
            ECBase::ECString name = tag->CheckedSubstring(6, 0xffffffff);
            for (unsigned int i = 1; i < list.size(); ++i)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(list[i]);
                if (obj != 0 && obj->tagText.operator==(name))
                {
                    int found = *(unsigned int *)list.At(i);
                    return found;
                }
            }
        }
        else
        {
            if (index == 0)
            {
                index = tag->CheckedSubstring(9, 0xffffffff).WideToLongSigned();
            }
            if (list.size() > (unsigned int)index)
            {
                int v = *(unsigned int *)list.At(index);
                return v == ownerId ? -1 : v;
            }
        }
    }
    else
    {
        CCCreature *obj = g_clientExoApp->GetCreatureById(ownerId);
        if (obj == 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            unsigned int leader = party->leader.Get();
            obj = g_clientExoApp->GetCreatureById(leader);
        }
        if (obj)
            return obj->FindNearestByTag(tag, includeInactive, 0.0f, foundFlag);
    }
    return -1;
}
