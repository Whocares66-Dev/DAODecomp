// The original translation unit of the object 0x007D9660..0x007D98D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EC/Cutscene/Actor/ActionLinkToActor.h"

namespace std
{
template <> void list<void *>::push_back(void *const &);

}

// Proven Actor fields used by this action; the shared owner is still partial.
struct ActorLinkFields
{
    int pad0[0xe0 / 4];
    Math::Vector4f originPos;
    Quaternion originOri;
    int unk100[8];
    unsigned char flag120;
    unsigned char pad121[15];
    Math::Vector4f clipTravelPosition;
    Quaternion clipTravelOrientation;
};

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

extern CRules *g_rules;

#include "GraphicsStructures/CrustHookMap.h"

typedef std::vector<void *> HookList;

template <> HookList::const_iterator HookList::begin() const;

template <> HookList::const_reference HookList::const_iterator::operator*() const;

namespace EC
{
namespace Cutscene
{
class Actor::HookItem
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual ECBase::ECString *GetName();
};

class Actor::ModelHandle
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void *a);
    virtual void vf14(void *a);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual int vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual ModelHandle *vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    virtual void *vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0(ModelHandle *b, ModelHandle *c, int x, const Math::Vector4f *position,
                      const Quaternion *orientation);
    virtual void vfF4();
    virtual void vfF8(void *h);
};

} // namespace Cutscene

} // namespace EC

#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Gff4/ImageView.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "WStringMap.h"
#include "dao_vc8_intrin.h"
#undef FindResource
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

typedef EC::Cutscene::Actor::ActionFrameBufferEffect FrameAction;

typedef FrameAction::Key Key;

typedef FrameAction::ParameterValue ParameterValue;

template __declspec(noinline) void std::vector<Key>::_Tidy();

template __declspec(noinline) void std::vector<ParameterValue>::_Tidy();

static __forceinline Key *KeyAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &FrameAction::s_emptyKey;
}

static __forceinline Key *DefaultAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        Key *found = (Key *)((char *)keys.RawFirst() + off);
        _ReadWriteBarrier();
        return found;
    }
    _ReadWriteBarrier();
    return &FrameAction::s_emptyKey;
}

static __forceinline Key *KeyAtUncached(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &FrameAction::s_emptyKey;
}

static __forceinline ParameterValue *ParamAt(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (parameters.RawFirst() == 0 || j >= (unsigned)(parameters.RawLast() - parameters.RawFirst()))
        return &FrameAction::s_emptyParameter;
    _ReadWriteBarrier();
    return (ParameterValue *)((char *)parameters.RawFirst() + off);
}

static __forceinline ParameterValue *ParamAtTarget(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (j < parameters.InlineSize())
    {
        _ReadWriteBarrier();
        return (ParameterValue *)((char *)parameters.RawFirst() + off);
    }
    return &FrameAction::s_emptyParameter;
}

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

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D9660
Actor::ActionLinkToActor::~ActionLinkToActor()
{
    Unlink();
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    Renderer::FrameBufferEffect *e = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(e);
    if (effect)
    {
        delete effect;
    }
}

static __forceinline const wchar_t *ReadName(Gff4::StructReader &reader, unsigned id)
{
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &fallback));
}

static __forceinline Gff4::ListReader ReadParameters(Gff4::StructReader &reader)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(0x1592);
    if (field)
    {
        int fieldOffset = field->unk08;
        unsigned offset = *reinterpret_cast<unsigned *>(fieldOffset + reader.dataPtr);
        if (offset != ~0u)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            unsigned image = reinterpret_cast<unsigned>(reader.image);
            unsigned base = reader.image->dataBase + image;
            return Gff4::ListReader(base + offset, image, reader.imageSize, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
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
