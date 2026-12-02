// The original translation unit of the object 0x007CF840..0x007CFE70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EC/Cutscene/Actor/ActionSpeakLine.h"
#include "Conversation.h"
#include "CutscenePlayer.h"
#include "Gff4/StructReader.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "ECLog.h"
#include "EclipseGame.h"
#include "EngineServices.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "GameModeController.h"
#include "GameModeCutscene.h"
#include "GameModeDialog.h"
#include "Stub.h"

namespace GUI
{
void __fastcall InvokeConversationOnNPCLineFinished(GameModeDialog *dialog);

}

static __forceinline void ClearCutsceneSubtitle(GameModeController *controller, LocString &line)
{
    if (controller->GetGameMode() == 5)
    {
        GameModeCutscene *cutscene = static_cast<GameModeCutscene *>(controller->modes[5]);
        cutscene->ClearSubtitle(*line.GetText());
    }
}

// Use the caller-provided return slot for Actor::GetPosition.
static __forceinline Math::Vector4f *GetActorPosition(EC::Cutscene::Actor *actor, Math::Vector4f *out)
{
    typedef Math::Vector4f *(EC::Cutscene::Actor::*GetPositionOut)(Math::Vector4f *);
    return (actor->*reinterpret_cast<GetPositionOut>(&EC::Cutscene::Actor::GetPosition))(out);
}

#include "EC/Cutscene/Actor/ActionTogglePhysics.h"
#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "CAppearance.h"

void SetModelGoreThreshold(void *model, float goreLevel);

struct TemplateBuf
{
    int pad[4];
    ~TemplateBuf()
    {
    }
};

#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"
#include "EC/Cutscene/Actor/ActionDrawWeapon.h"
#include "AnimBaseWield.h"
#include "ProjectileCache.h"
#include "CRules.h"

// FUNCTION: 0x007CF840
void EC::Cutscene::Actor::ActionSpeakLine::Update(float dt, float tLocal)
{
    Math::Vector4f pos;
    if (tLocal < 0.001 && tLocal - dt <= 0.0 && !actor->player->seekMode)
    {
        if (!playbackAttempted)
        {
            playbackAttempted = 1;
            if (voiceEvent && actor->player->area)
            {
                GetActorPosition(actor, &pos);
                ECBase::ECString reverb;
                actor->player->area->GetReverbPresetAtPoint(&pos.x, &reverb);
                voiceEvent->SetReverbPresetName(reverb);
            }
            if (!facialAnimSetName.empty() && !facialAnimGroupName.empty() && !isTextOnly &&
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName))
            {
                FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
                if (p)
                {
                    SoundEventInstance *sound =
                        EclipseGame::Get() && static_cast<unsigned char>(EclipseGame::Get()->IsCapturingMovie())
                            ? 0
                            : voiceEvent;
                    if (p->PlayAnimation(&facialAnimSetName, &facialAnimGroupName, sound, unk68, false))
                        isSpeaking = true;
                }
            }
            if (!isSpeaking)
            {
                if (voiceEvent)
                {
                    voiceEvent->Set3DPosition(GetActorPosition(actor, &pos));
                    voiceEvent->SetOrientationFromQuat(static_cast<float *>(actor->GetOrientation(&pos)));
                    if (!voiceEvent->IsPlaying(true) && voiceEvent->Start(0, false))
                        isSpeaking = true;
                }
            }
            if (isSpeaking)
                ++actor->player->speakingLines;
            if (actor->player->state == 3 && g_clientExoApp)
            {
                ECBase::ECString line(*text.GetText());
                CCObject *obj = actor->boundPlaceableId != -1 ? g_clientExoApp->GetObjectById(actor->boundPlaceableId)
                                                              : actor->GetMappedCreature();
                GameModeController *controller = g_clientExoApp->gameModeController;
                if (controller->GetGameMode() == 5)
                {
                    GameModeCutscene *mode = static_cast<GameModeCutscene *>(controller->modes[5]);
                    mode->SetSubtitle(line, isSpeaking);
                }
                else if (controller->GetGameMode() == 4)
                {
                    GameModeDialog *mode = static_cast<GameModeDialog *>(controller->modes[4]);
                    mode->SetNPCLine(line, isSpeaking);
                }
                if (Stub::ReturnFalse())
                {
                    const wchar_t *tag;
                    if (!obj)
                        tag = L"";
                    else
                        tag = obj->tagText.c_str();
                    ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\ccutscene.cpp", 0x2555, 0x2b,
                               L"RESREF: %ls STATEMENT (%ls): %ls", actor->player->name.c_str(), tag,
                               text.GetText()->c_str());
                }
            }
        }
    }
    else if (actor->player->state == 5 && actor->player->seekMode && !facialAnimSetName.empty() &&
             !facialAnimGroupName.empty() && !isTextOnly &&
             FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName))
    {
        FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
        if (p)
            p->SeekAnimation(&facialAnimSetName, &facialAnimGroupName, static_cast<double>(tLocal), unk68);
    }
    if (isSpeaking)
    {
        if (voiceEvent && voiceEvent->IsPlaying(true))
        {
            voiceWasPlaying = 1;
        }
        else
        {
            FacialAnimation::FacialAnimationPlayer *player;
            if (voiceWasPlaying || (player = actor->GetFacialAnimationPlayer()) == 0 || !player->IsPlaying())
            {
                --actor->player->speakingLines;
                isSpeaking = false;
                if (actor->player->state == 3 && g_clientExoApp)
                {
                    GameModeController *controller = g_clientExoApp->gameModeController;
                    if (controller->GetGameMode() == 5)
                    {
                        GameModeCutscene *mode = static_cast<GameModeCutscene *>(controller->modes[5]);
                        mode->ClearSubtitle(*text.GetText());
                    }
                    else if (controller->GetGameMode() == 4)
                    {
                        GUI::InvokeConversationOnNPCLineFinished(static_cast<GameModeDialog *>(controller->modes[4]));
                    }
                }
            }
        }
    }
}

static __forceinline const wchar_t *ReadSpeakLineName(Gff4::StructReader *reader, unsigned id, const wchar_t *&fallback,
                                                      Gff4::TemplateView &view)
{
    fallback = L"";
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

// From
// src/Conversation/0x007CFC90_EC_Cutscene_Actor_ActionTogglePhysics_Update.cpp
// FUNCTION: 0x007CFC90
void EC::Cutscene::Actor::ActionTogglePhysics::Update(float dt, float tLocal)
{
    this->actor->SetClothPhysics(this->field_0x28);
}

// From src/Conversation/0x007CFCA0_EC_Cutscene_Actor_ActionSetGore_Update.cpp
// FUNCTION: 0x007CFCA0
void EC::Cutscene::Actor::ActionSetGore::Update(float dt, float tLocal)
{
    CCCreature *creature = (CCCreature *)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(unk28);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    void *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(entity, unk28);
    }
}

// From src/Conversation/0x007CFD00_EC_Cutscene_Actor_ActionSetGore_Reset.cpp
// FUNCTION: 0x007CFD00
void EC::Cutscene::Actor::ActionSetGore::Reset()
{
    CCCreature *creature = (CCCreature *)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(0.0f);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    void *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(entity, 0.0f);
    }
}

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(reinterpret_cast<const Vector3 &>(this->actor->travelSlope));
    this->actor->SetStageLocalOrientation(Quaternion::FromYawPitchRoll(angle, 0.0f, 0.0f), 1);
}

// From
// src/Conversation/0x007CFDB0_EC_Cutscene_Actor_ActionDrawWeapon_AttachSlot.cpp
// FUNCTION: 0x007CFDB0
void EC::Cutscene::Actor::ActionDrawWeapon::AttachSlot(unsigned int slot, unsigned int columnHash)
{
    unsigned int local8;
    AnimBaseWield *w = 0;
    AnimBase *inptr = static_cast<AnimBase *>(actor->GetEntity());
    if (inptr != 0 && (inptr->flags & 2) != 0)
    {
        w = dynamic_cast<AnimBaseWield *>(inptr);
        if (w != 0)
        {
            CAppearance *app = actor->GetAppearanceRecord();
            if (app != 0)
            {
                unsigned int base = app->GetSlotBaseItem((unsigned char)slot);
                local8 = 0xffffffff;
                bool ok = g_rules->GetInt(6, base, columnHash, (int *)&local8);
                if (ok)
                {
                    unsigned char gender = app->gender;
                    unsigned short appType = app->appearanceType;
                    unsigned int base0 = app->GetSlotBaseItem(0);
                    w->AttachWeaponToNode(slot & 0xff, local8, appType, gender, base0, base);
                }
            }
        }
    }
}
