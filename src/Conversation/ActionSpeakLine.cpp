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
    if (voiceEvent != 0)
    {
        if (voiceEvent->IsPlaying(1))
        {
            voiceEvent->Stop(1);
        }
    }
    playbackAttempted = 0;
    isSpeaking = 0;
    voiceWasPlaying = 0;
}

// FUNCTION: 0x007CE6B0
void EC::Cutscene::Actor::ActionSpeakLine::SetPaused(bool paused)
{
    if (actor->GetFacialAnimationPlayer() == 0)
    {
        if (voiceEvent != 0)
        {
            if (voiceEvent->IsPlaying(1))
            {
                if (paused)
                {
                    voiceEvent->Pause();
                    return;
                }
                voiceEvent->Resume();
            }
        }
    }
}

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
    if (voiceEvent != 0)
    {
        if (actor->player->skipped == false)
        {
            voiceEvent->PinProject(true);
            voiceEvent = 0;
        }
        else
        {
            voiceEvent->FreeEvent();
            SoundEventInstance *s = voiceEvent;
            if (s != 0)
            {
                delete s;
                voiceEvent = 0;
            }
        }
    }
    FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
    mgr->UnloadAnimSet(&facialAnimSetName);
    if (actor->player->state == 3 && g_clientExoApp != 0)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        ClearCutsceneSubtitle(gmc, text);
    }
    isSpeaking = 0;
    playbackAttempted = 0;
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
        facialAnimSetName.Assign(ReadSpeakLineName(reader, 0x15ba, defaultName, view));
        projectName = ReadSpeakLineName(reader, 0x15bb, defaultName, view);
    }
    ECBase::ECString project(projectName);
    Gff4::Field *line;
    {
        unsigned char defaultByte;
        Gff4::TemplateView flagsView;
        line = reader->GetTemplateView(&flagsView)->FindFieldById(0x16);
        playbackAttempted = 0;
        isSpeaking = 0;
        voiceWasPlaying = 0;
        defaultByte = 0;
        Gff4::Field *byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bc);
        unk68 = reader->ReadByte(byte, &defaultByte);
        defaultByte = 0;
        byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bd);
        isTextOnly = reader->ReadByte(byte, &defaultByte) != 0;
        voiceEvent = 0;
    }
    if (!isTextOnly)
    {
        actor->player->LoadSoundProject(project);
        ECBase::ECString path;
        if (line)
        {
            Conversation::BuildVoiceOverName(text.stringId, project, &path, &facialAnimGroupName);
            facialAnimSetName = facialAnimGroupName;
        }
        if (!path.empty())
        {
            voiceEvent = new SoundEventInstance;
            if (!voiceEvent->Resolve(path, false, false, 0) && voiceEvent)
            {
                delete voiceEvent;
                voiceEvent = 0;
            }
        }
        if (voiceEvent)
            actor->soundEmitter.AttachInstance(voiceEvent);
        if (!facialAnimSetName.empty() && !facialAnimGroupName.empty())
            FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName);
    }
    stop = 1e10f;
}
