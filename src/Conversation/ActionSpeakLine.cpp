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

// FUNCTION: 0x007CE660
void EC::Cutscene::Actor::ActionSpeakLine::Stop()
{
    FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(true, true);
    }
    if (unk64 != 0)
    {
        if (unk64->IsPlaying(1))
        {
            unk64->Stop(1);
        }
    }
    unk60 = 0;
    unk61 = 0;
    unk62 = 0;
}

// FUNCTION: 0x007CE6B0
void EC::Cutscene::Actor::ActionSpeakLine::SetPaused(bool paused)
{
    if (actor->GetFacialAnimationPlayer() == 0)
    {
        if (unk64 != 0)
        {
            if (unk64->IsPlaying(1))
            {
                if (paused)
                {
                    unk64->Pause();
                    return;
                }
                unk64->Resume();
            }
        }
    }
}

// FUNCTION: 0x007CF840
void EC::Cutscene::Actor::ActionSpeakLine::Update(float dt, float tLocal)
{
    Math::Vector4f pos;
    if (tLocal < 0.001 && tLocal - dt <= 0.0 && !actor->player->field_0x118)
    {
        if (!unk60)
        {
            unk60 = 1;
            if (unk64 && actor->player->area)
            {
                GetActorPosition(actor, &pos);
                ECBase::ECString reverb;
                actor->player->area->GetReverbPresetAtPoint(&pos.x, &reverb);
                unk64->SetReverbPresetName(reverb);
            }
            if (!unk28.empty() && !unk44.empty() && !unk6c &&
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&unk28))
            {
                FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
                if (p)
                {
                    SoundEventInstance *sound =
                        EclipseGame::Get() && static_cast<unsigned char>(EclipseGame::Get()->IsCapturingMovie())
                            ? 0
                            : unk64;
                    if (p->PlayAnimation(&unk28, &unk44, sound, unk68, false))
                        unk61 = true;
                }
            }
            if (!unk61)
            {
                if (unk64)
                {
                    unk64->Set3DPosition(GetActorPosition(actor, &pos));
                    unk64->SetOrientationFromQuat(static_cast<float *>(actor->GetOrientation(&pos)));
                    if (!unk64->IsPlaying(true) && unk64->Start(0, false))
                        unk61 = true;
                }
            }
            if (unk61)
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
                    mode->SetSubtitle(line, unk61);
                }
                else if (controller->GetGameMode() == 4)
                {
                    GameModeDialog *mode = static_cast<GameModeDialog *>(controller->modes[4]);
                    mode->SetNPCLine(line, unk61);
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
    else if (actor->player->state == 5 && actor->player->field_0x118 && !unk28.empty() && !unk44.empty() && !unk6c &&
             FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&unk28))
    {
        FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
        if (p)
            p->SeekAnimation(&unk28, &unk44, static_cast<double>(tLocal), unk68);
    }
    if (unk61)
    {
        if (unk64 && unk64->IsPlaying(true))
        {
            unk62 = 1;
        }
        else
        {
            FacialAnimation::FacialAnimationPlayer *player;
            if (unk62 || (player = actor->GetFacialAnimationPlayer()) == 0 || !player->IsPlaying())
            {
                --actor->player->speakingLines;
                unk61 = false;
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

// From
// src/Conversation/0x007D9760_EC_Cutscene_Actor_ActionSpeakLine_ActionSpeakLine.cpp
// FUNCTION: 0x007D9760
EC::Cutscene::Actor::ActionSpeakLine::~ActionSpeakLine()
{
    FacialAnimation::FacialAnimationPlayer *fap = actor->GetFacialAnimationPlayer();
    if (fap != 0)
    {
        fap->StopAnimation(false, actor->player->playedThrough == false);
        if (actor->player->skipped != false)
        {
            fap->CancelFadeOut();
        }
    }
    if (unk64 != 0)
    {
        if (actor->player->skipped == false)
        {
            unk64->PinProject(true);
            unk64 = 0;
        }
        else
        {
            unk64->FreeEvent();
            SoundEventInstance *s = unk64;
            if (s != 0)
            {
                delete s;
                unk64 = 0;
            }
        }
    }
    FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
    mgr->UnloadAnimSet(&unk28);
    if (actor->player->state == 3 && g_clientExoApp != 0)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        ClearCutsceneSubtitle(gmc, text);
    }
    unk61 = 0;
    unk60 = 0;
}

static __forceinline const wchar_t *ReadSpeakLineName(Gff4::StructReader *reader, unsigned id, const wchar_t *&fallback,
                                                      Gff4::TemplateView &view)
{
    fallback = L"";
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

// FUNCTION: 0x007DC0D0
EC::Cutscene::Actor::ActionSpeakLine::ActionSpeakLine(Gff4::StructReader *reader, Actor *owner) : Action(reader, owner)
{
    reader->GetLocalisedString(0x16, LocString()).CopyTo(&text);
    const wchar_t *projectName;
    Gff4::TemplateView view;
    {
        const wchar_t *defaultName;
        unk28.Assign(ReadSpeakLineName(reader, 0x15ba, defaultName, view));
        projectName = ReadSpeakLineName(reader, 0x15bb, defaultName, view);
    }
    ECBase::ECString project(projectName);
    Gff4::Field *line;
    {
        unsigned char defaultByte;
        Gff4::TemplateView flagsView;
        line = reader->GetTemplateView(&flagsView)->FindFieldById(0x16);
        unk60 = 0;
        unk61 = 0;
        unk62 = 0;
        defaultByte = 0;
        Gff4::Field *byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bc);
        unk68 = reader->ReadByte(byte, &defaultByte);
        defaultByte = 0;
        byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bd);
        unk6c = reader->ReadByte(byte, &defaultByte) != 0;
        unk64 = 0;
    }
    if (!unk6c)
    {
        actor->player->LoadSoundProject(project);
        ECBase::ECString path;
        if (line)
        {
            Conversation::BuildVoiceOverName(text.stringId, project, &path, &unk44);
            unk28 = unk44;
        }
        if (!path.empty())
        {
            unk64 = new SoundEventInstance;
            if (!unk64->Resolve(path, false, false, 0) && unk64)
            {
                delete unk64;
                unk64 = 0;
            }
        }
        if (unk64)
            actor->soundEmitter.AttachInstance(unk64);
        if (!unk28.empty() && !unk44.empty())
            FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&unk28);
    }
    stop = 1e10f;
}
