// The original translation unit of the object 0x007CE660..0x007CE740 (tools/tu_map.py), functions in exe order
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

#include "EC/Cutscene/Actor/ActionSetFog.h"

namespace Graphics
{
void SetFogOverride(const void *fog_or_null);

}

namespace Gff4
{
class TemplateRef
{
  public:
    int a, b, c, d;
};

} // namespace Gff4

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

static __forceinline const wchar_t *ReadSpeakLineName(Gff4::StructReader *reader, unsigned id, const wchar_t *&fallback,
                                                      Gff4::TemplateView &view)
{
    fallback = L"";
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

// From src/Conversation/0x007CE6F0_EC_Cutscene_Actor_ActionSetFog_Update.cpp
#define field_0x30 fog.value

// FUNCTION: 0x007CE6F0
void EC::Cutscene::Actor::ActionSetFog::Update(float dt, float tLocal)
{
    struct __declspec(align(16)) FogBlock
    {
        float a, b, c, d;
        float f40;
        float f44;
        float f48;
    } local;
    local.f44 = this->field_0x44;
    *(__m128 *)&local = this->field_0x30;
    local.f40 = this->field_0x40;
    local.f48 = this->field_0x48;
    Graphics::SetFogOverride(this->field_0x28 ? &local : 0);
}

#undef field_0x30
