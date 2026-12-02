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
