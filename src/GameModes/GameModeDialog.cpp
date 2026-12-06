// The original translation unit of the object 0x0068CBD0..0x00692DF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#define LOCSTRING_ASSIGN

bool IsLogSuppressed();

#include <xlocale>
#include "MapWithDescriptor.h"
#include "dao_vc8_intrin.h"
#include <windows.h>
#undef FindResource
#include "GameModeDialog.h"
#include "AnimBase.h"
#include "C2DASource.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CScriptEvent.h"
#include "ConversationLine.h"
#include "LodManager.h"
#include "LookAt.h"
#include "EC/ChunkManager.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "CameraRig.h"
#include "ClientAIMaster.h"
#include "Conversation.h"
#include "ConversationData.h"
#include "CutscenePlayer.h"
#include "ECBase/ECDynArray.h"
#include "ECLog.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "EngineServices.h"
#include "GUI/InvokeCallbackMessage.h"
#include "GameModeController.h"
#include "GameModeDialogData.h"
#include "GameModes.h"
#include "GdaStore.h"
#include "Graphics/IMoviePlayer.h"
#include "IGUISystem.h"
#include "InputModes.h"
#include "Journal.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MovementPath.h"
#include "OnlineFeatures.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "SelectResponseMessage.h"
#include "SkipDialogMessage.h"
#include "SmartData/Attribute.h"
#include "SoundManager.h"
#include "WideStringStream.h"
#include <vector>
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include "Gff4/Field.h"
#include "Gff4/GenericRef.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Animation/AnimationManager.h"
#include "Math/Vector3.h"
#include "ECBase/ECDynArrayOps.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "Renderer/LightManagerDefault.h"
#include "CProjectileManager.h"
#include <algorithm>
#include <functional>
#include <math.h>
#include "Core/Vector.h"
#include "Core/ListQueue.h"
#include "Map.h"
#include "ECBase/ECString.h"
#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/Action.h"
#include "EC/Cutscene/Curve.h"
#include "Resources.h"
#include "MusicController.h"
#include "Stage.h"
#include "Quaternion.h"
#include "Math/Vector4f.h"
#include "CGameObject.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "GraphicsStructures/Object.h"
#include "IAreaLayout.h"
#include "CCPlaceable.h"
#include "GameModeMovie.h"
#include <stdlib.h>
#include <string.h>
#include "AmbientDialogEntry.h"
#include "CAmbientDialogManager.h"
#include "Gff4/ImageView.h"
#include "ResourceHandle.h"
#include "CClientOptions.h"
#include <new>
#include "NameSlot.h"
#include "Multithreading/Mutex.h"
#include "BuildVersion.h"
#include "RandomGenerator.h"
#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ConversationFile.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include "CCPlayer.h"
#include "CAppearance.h"
#include "AIMaster.h"
#include "MovementController.h"
#include "ObjectTimer.h"
#include "SEffectsHolder.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "PlotManager.h"
#include "CVirtualMachine.h"
#include <intrin.h>
#include <string>
#include <cstring>
#include "Scripting/VMOpcodes.h"
#include "Response.h"
#include "Messages/Private/MessageHandler.h"
#include "SmartData/TokenManager.h"
#include "GameModeCutscene.h"
#include "GameModeCutsceneData.h"
#include "GameMode.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "SkipCutsceneMessage.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "Physics/PhysicsScene.h"
#pragma intrinsic(_ReadBarrier)

void *__cdecl GetControlledCreature();

namespace ECMemory
{
void __cdecl Free(void *p);

}

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

typedef ECBase::ECList<unsigned int>::Cursor HostileCursor;

template __declspec(noinline) HostileCursor::pair();

// FUNCTION: 0x00AD0ED0 `dynamic initializer for 'DAT_00c34e18''
// FUNCTION: 0x00AD6F20 `dynamic atexit destructor for 'DAT_00c34e18''
MapWithDescriptor DAT_00c34e18((LocString()));
// FUNCTION: 0x00AD0F00 `dynamic initializer for 'DAT_00c34e50''
// FUNCTION: 0x00AD6F30 `dynamic atexit destructor for 'DAT_00c34e50''
MapWithDescriptor DAT_00c34e50((LocString()));
// FUNCTION: 0x00AD0F30 `dynamic initializer for 'DAT_00c34e88''
// FUNCTION: 0x00AD6F40 `dynamic atexit destructor for 'DAT_00c34e88''
MapWithDescriptor DAT_00c34e88((LocString()));
// FUNCTION: 0x00AD0F60 `dynamic initializer for 'DAT_00c34ec0''
// FUNCTION: 0x00AD6F50 `dynamic atexit destructor for 'DAT_00c34ec0''
MapWithDescriptor DAT_00c34ec0((LocString()));

static ECBase::ECString s_depthOfFieldEffectName(L"da_dof");

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SelectResponseMessage,
                                                        &GameModeDialog::HandleMessage>
    SelectResponseHandler;

template <> inline SelectResponseHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeDialog::HandleMessage_SelectResponseMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SkipDialogMessage,
                                                        &GameModeDialog::HandleMessage>
    Handler_0x0068F1F0;

template <> inline Handler_0x0068F1F0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeDialog::HandleMessage_SkipDialogMessage);
}

__forceinline LocString &LocString::operator=(const LocString &src)
{
    resolved = src.resolved;
    stringId = src.stringId;
    text = src.text;
    tlkFlag = src.tlkFlag;
    hasText = src.hasText;
    isLiteral = src.isLiteral;
    return *this;
}

static __forceinline void CopyReplyText(Conversation *&conversation, int replyIndex, LocString &text)
{
    if (replyIndex != -1)
        text = conversation->GetLineLocString(replyIndex);
}

static __forceinline void SendToGUISystem(GUI::InvokeCallbackMessage &message, IGUISystem *system)
{
    Messages::Send(&message, (Messages::MessageReceiver *)system);
}

static __forceinline float InitialPosition(Math::Vector4f &v)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return 0.0f;
}

// copies x, y and z only, each float stored as it is loaded
template <class T>
static __forceinline const T &CopyPosition(Math::Vector4f &dst, const Math::Vector4f &src, const T &next)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return next;
}

// The mode name is the caller's temporary, converted from the literal at the
// call: an inline helper taking const ECString&, the slot shared with the
// caller's earlier temporary.
static __forceinline void DeactivateDialogInputMode(int *slot, const ECBase::ECString &name)
{
    *slot = 0;
    InputModes::Get()->Deactivate(slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern unsigned char g_captureMovie;

extern const unsigned int DAT_00AF046C;

inline void PushBackUnique(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
}

__forceinline unsigned char ReadLineAmbientHelper(Conversation *dlg, int line)
{
    unsigned char defaultValue = 0;
    int out1[4], out2[4];
    Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(dlg->GetLine(out1, line));
    void *field = reader->GetTemplateView(out2)->FindFieldById(Gff4::FieldId::ConversationLineAmbient);
    return reader->ReadByte(field, &defaultValue);
}

__forceinline int GetLocalIntHelper(ScriptVariableTable *sb, unsigned int index)
{
    int key[2] = {0, (int)index};
    return sb->ForScript_GetLocalInt((const ScriptVariableKey *)key);
}

__forceinline SmartData::Attribute<unsigned int, ObjectIDMemberLookup> *GetPartyLeader(CCParty *party)
{
    return &party->leader;
}

__forceinline bool ContainsUInt(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    return v.VectorContains(value);
}

typedef Messages::Private::MemberFunctionMessageHandler<ConversationData, SelectResponseMessage,
                                                        &ConversationData::HandleMessage>
    ConversationSelectResponseHandler;

Messages::ClassInfo ConversationData::s_classInfo = {-1, 0};

Messages::ClassInfo GameModeCutscene::s_classInfo = {-1, 0};

class CutscenePlayer;

extern LodManager g_lodManager;

extern CClientOptions *g_ClientOptions;

namespace ECBase
{
class ECString;

}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage,
                                                        &GameModeCutscene::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCutscene::HandleMessage_SkipCutsceneMessage);
}

// The names below are the caller's temporaries, built from the literals at the
// call.
static __forceinline void CopyCameraXYZ(float *dst, const Math::Vector4f &src)
{
    dst[0] = src.x;
    dst[1] = src.y;
    dst[2] = src.z;
}

static __forceinline void CopyCameraOrientation(Quaternion &dst, const Quaternion &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
}

static __forceinline void ActivateCutsceneInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

// FUNCTION: 0x0068CBD0
void ConversationData::SetTextAndHasVO(const ECBase::ECString &text, bool value)
{
    npcLine.Set(text);
    hasVO.Set(value);
}

// From src/GameModes/0x0068CC00_GameModeDialogData_FreeContents.cpp
// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation *c = this->conversation;
    if (c != 0)
    {
        c->~Conversation();
        ::operator delete(c);
        this->conversation = 0;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf0C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeDialogData::vf0C()
{
    return reinterpret_cast<int>(this);
}

// FUNCTION: 0x0068CC30
bool GameModeDialog::IsParticipant(unsigned int creatureId)
{
    if (!leaving)
    {
        if (conversation != 0)
        {
            return conversation->HasParticipant(creatureId);
        }
        if (lineCutscene != 0)
        {
            return lineCutscene->IsObjectBound(creatureId);
        }
    }
    return false;
}

int GameModeDialog::vf78(int)
{
    return 1;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// folded in the exe with Stub::GetByte_0x2BC (0x00561A60)
bool GameModeDialog::IsFinished()
{
    return finished;
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
bool GameModeDialog::TakesData()
{
    return true;
}

extern GUI::ScaleformManager *g_scaleformManager;

// FUNCTION: 0x0068CC60
void GameModeDialog::InvokeConversationOnNPCLineFinished()
{
    GuiMovie *movie = g_scaleformManager->FindMovie("conversation");
    if (movie != 0)
    {
        GFxValue result;
        movie->Invoke("Conversation.OnNPCLineFinished", &result, 0, 0);
    }
}

// FUNCTION: 0x0068CCF0
bool GameModeDialog::IsPointInBounds(float *xy)
{
    return boundsMin.x < xy[0] && xy[0] < boundsMax.x && boundsMin.y < xy[1] && xy[1] < boundsMax.y;
}

// From src/GameModes/0x0068CD50_GameModeDialog_UpdateCursorShape.cpp
// FUNCTION: 0x0068CD50
void GameModeDialog::UpdateCursorShape(float dt)
{
    GameMode::UpdateIdleCursor(dt);
}

// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (captureFrameRate != 0.0f)
    {
        return 1;
    }
    return 0;
}

bool GameMode::IsFinished()
{
    return false;
}

// FUNCTION: 0x0068CD80
ECBase::ECString GameModeDialog::GetReplyIconLabel(int icon)
{
    int buf[1];

    C2DASource *table = g_rules->gdaStore->FindTable(0xca);
    if (table == 0)
    {
        return ECBase::ECString(L"???");
    }
    ECBase::ECString label;
    buf[0] = 0;
    table->GetIntByRowId(icon, 0x406341be, &buf[0]);
    if (buf[0] != 0)
    {
        label = *(ECBase::ECString *)LocString(buf[0]).GetText();
    }
    else
    {
        table->GetStringByRowId(icon, 0xb22d0123, &label);
        label = L"?" + label;
    }
    return label;
}

// FUNCTION: 0x0068CED0
void GameModeDialog::SetNPCLine(const ECBase::ECString &text, bool hasVO)
{
    conversationData.SetTextAndHasVO(text, hasVO);
}

// From src/GameModes/0x0068CEE0_GameModeDialogData_Create.cpp
// FUNCTION: 0x0068CEE0
void *GameModeDialogData::Create(unsigned int ownerId, unsigned int targetId, ECBase::ECString *name,
                                 unsigned char force)
{
    Conversation *c = new Conversation();
    if (c != 0)
    {
        if (c->Open(ownerId, targetId, name))
        {
            void *mem = ::operator new(0xc);
            if (mem != 0)
            {
                GameModeDialogData *d = (GameModeDialogData *)mem;
                d->GameModeDialogData::GameModeDialogData(c, force);
                return d;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0068CFA0
void *GameModeDialog::GetHeroCreature()
{
    CClientExoApp *app = g_clientExoApp;
    if (app == 0)
    {
        return 0;
    }
    CCParty *party = app->GetParty();
    unsigned int hero = party->GetHero();
    return app->GetCreatureById(hero);
}

// From src/Conversation/0x0068CFD0_Conversation_GetVOBank.cpp
// FUNCTION: 0x0068CFD0
void *Conversation::GetVOBank()
{
    void *defaultValue = L"";
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    dlgImage.GetRootStructReader(&root);
    void *field = root.GetTemplateView(&tmp)->FindFieldById(Gff4::FieldId::ConversationVOBank);
    return root.ReadStringPtr(field, &defaultValue);
}

// FUNCTION: 0x0068D020
bool GameModeDialog::QueueReply(unsigned int index)
{
    if (offeredReplies.size() > index)
    {
        queuedReply = index;
        return true;
    }
    return false;
}

// FUNCTION: 0x0068D050
bool GameModeDialog::HandleMessage_SelectResponseMessage(const ::SelectResponseMessage &message)
{
    if (finished || !(inputLockout <= 0.0f))
        return false;
    bool take =
        offeredReplies.size() > (unsigned)message.responseIndex && !continueWaitsForClick &&
        (*(int *)offeredReplies.At(message.responseIndex) == -1 ||
         conversation->GetLineLocString(*(unsigned int *)offeredReplies.At(message.responseIndex)).GetText()->empty());
    if (!take)
    {
        bool ok = QueueReply(message.responseIndex);
        if (ok)
        {
            GUI::InvokeCallbackMessage cb(L"conversation", L"Conversation.HandleResponseSelection",
                                          ECBase::ECString((long)message.responseIndex, (const wchar_t *)0));
            SendToGUISystem(cb, g_clientExoApp->guiSystem);
        }
        return ok;
    }
    return false;
}

// FUNCTION: 0x0068D260
bool ConversationData::HandleMessage_SelectResponseMessage(const SelectResponseMessage &message)
{
    return owner->HandleMessage_SelectResponseMessage(message);
}

// FUNCTION: 0x0068D270
void *GameModeDialog::GetCameraPartner()
{
    void *creature = GetControlledCreature();
    bool useHero = true;
    if (creature != 0)
    {
        if (static_cast<CGameObject *>(creature)->CGameObject_data.Get() != ownerId)
        {
            useHero = false;
        }
    }
    if (useHero)
    {
        return GetHeroCreature();
    }
    return creature;
}

// From src/Conversation/0x0068D2A0_Response_Response.cpp
// FUNCTION: 0x0068D2A0
Response::Response(const ECBase::ECString &text, int icon) : attrStr(text), attrInt(icon)
{
    AddNamedMember(L"Text", &attrStr);
    AddNamedMember(L"Icon", &attrInt);
}

// From src/Conversation/0x0068D420_Response_Response.cpp
// FUNCTION: 0x0068D420 Response::~Response
void EmitResponseDestructor(Response *object)
{
    object->Response::~Response();
}

static __forceinline Math::Vector4f MultiplyVectorDouble(const Math::Vector4f &a, double b)
{
    return Math::Vector4f((float)(a.x * b), (float)(a.y * b), (float)(a.z * b));
}

static __forceinline float DialogueNudgeScale()
{
    return 0.0006091594696044922f;
}

// FUNCTION: 0x0068D4B0
void GameModeDialog::PlaceDialogueCamera()
{
    // The camera snaps: no blend time, default easing, no look-at focus point.
    float seconds = 0.0f;
    int easeKind = 0;
    __m128 *focus = 0;
    if (speakerId == -1 || !cameraRig)
        return;
    CCObject *obj = g_clientExoApp->GetObjectById(speakerId);
    if (!obj)
        return;
    CCCreature *creature = obj->GetCreature();
    CCObject *partner = static_cast<CCObject *>(GetCameraPartner());
    Math::Vector4f eye(0.0f, 0.0f, 0.0f);
    Math::Vector4f offset = MultiplyVectorDouble(obj->orientation, 0.8999999761581421);
    Math::Vector4f delta, planar;
    if (partner)
    {
        Math::Vector4f scratch;
        Quaternion q = Quaternion::FromYawPitchRoll(
            Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&obj->orientation)),
            Vector3::Elevation(reinterpret_cast<const Vector3 *>(&obj->orientation)), 0.0f);
        q.Normalize();
        if (creature)
        {
            Vector3 *(CCCreature::*eyesLocal)(Vector3 *) = &CCCreature::EyesLocal;
            const Vector3 *localEye = (creature->*eyesLocal)(reinterpret_cast<Vector3 *>(&delta));
            eye.v = Quaternion::RotateVector(&scratch, &q, localEye)->v;
        }
        else
        {
            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = 1.0f;
            eye.v = delta.v;
        }
        delta.x = eye.x;
        delta.y = eye.y;
        delta.z = 0.0f;
        planar.x = partner->position.x;
        planar.y = partner->position.y;
        planar.z = 0.0f;
        scratch.x = obj->position.x;
        scratch.y = obj->position.y;
        scratch.z = 0.0f;
        delta.v = _mm_sub_ps(_mm_sub_ps(planar.v, scratch.v), delta.v);
        if (creature)
        {
            offset.v =
                static_cast<Math::Vector4f *>(Vector3::Scale3(&delta, &Vector3::Normalized(&scratch, &delta)->x, 0.9f))
                    ->v;
        }
        else
        {
            offset.v = MultiplyVectorDouble(delta, 0.8999999761581421).v;
        }
    }
    Math::Vector4f look(eye.x, eye.y, (float)(eye.z - 0.05999999865889549));
    __m128 base = _mm_add_ps(obj->position.v, eye.v);
    planar.x = (float)(offset.x * 0.9659258127212524 - offset.y * 0.258819043636322);
    planar.y = (float)(offset.x * 0.258819043636322 + offset.y * 0.9659258127212524);
    delta.x = planar.x;
    delta.y = planar.y;
    delta.z = offset.z;
    __declspec(align(16)) Math::Vector4f position;
    position.v = _mm_add_ps(base, delta.v);
    cameraRig->SetPosition(&position, seconds, easeKind);
    cameraRig->SetFOV(
        (float)(40.0 / static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera())->GetAspectRatio()),
        seconds, easeKind);
    if (g_clientExoApp)
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area && area->chunkManager_658)
            area->chunkManager_658->streamPoint.v = position.v;
    }
    static float s_nudgeScale = DialogueNudgeScale();
    look.x += planar.x * s_nudgeScale + planar.y * 0.03489949554204941;
    look.y += planar.y * s_nudgeScale - planar.x * 0.03489949554204941;
    cameraRig->StartLookAt(obj->CGameObject_data.Get(), &look.v, focus);
}

// FUNCTION: 0x0068D810
void GameModeDialog::MarkFinished()
{
    CCObject *cam = (CCObject *)GetCameraPartner();
    if (cam != 0)
    {
        cam->SetFade(1.0f, false);
    }
    finished = true;
}

// From src/Conversation/0x0068D840_Conversation_GetLine.cpp
// FUNCTION: 0x0068D840
void *Conversation::GetLine(void *out, unsigned int index)
{
    Gff4::StructReader root;
    int buf[3];
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    int *list = (int *)root.GetListPtrById(buf, Gff4::FieldId::ConversationLineList);
    Gff4::GenericRef ref;
    int ref2[4] = {list[1], list[2], 0, 0};
    char *item = (char *)list[0] + index * 8;
    int v = *(int *)(item + 8);
    ref.block = (Gff4::Block *)ref2[0];
    ref.typeIndex = *(unsigned short *)(item + 4);
    ref.a = v;
    ref.imageSize = ref2[1];
    ref.GetStructReader((unsigned int *)out);
    return out;
}

// From src/Conversation/0x0068D8A0_Conversation_IsLineNoVOIngame.cpp
// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local20, lineIndex));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineNoVOIngame);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// From src/Conversation/0x007E2A70_CutscenePlayer_CutscenePlayer.cpp
class CCArea;

class Conversation;

class Resource;

namespace Gff4
{
class StructReader;

}

namespace Graphics
{
class ISceneInstance;

}

namespace EC
{
namespace Cutscene
{
class Actor;

class Curve;

} // namespace Cutscene

} // namespace EC

__forceinline void ZeroPosition(Math::Vector4f &v)
{
    v.x = 0;
    v.y = 0;
    v.z = 0;
}

static __forceinline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.block = 0;
    actions.imageSize = 0;
}

// FUNCTION: 0x0068D8F0
bool GameModeDialog::TakeReply(int index)
{
    if (!lineSkippedOnce)
        ++watchedCount;
    if (!lineHasCut && speakerId != -1)
    {
        CGameObject *gameObject = g_clientExoApp->GetGameObjectById(speakerId);
        if (gameObject)
        {
            CCObject *speaker = gameObject->AsObject();
            if (speaker)
            {
                static_cast<SEffectsHolder *>(speaker)->GetAnimation()->StopVoice(true, cancelFade);
                if (revertAnim)
                    speaker->Play(1, 1.0f, -2.0f, 1);
            }
        }
    }
    if (offeredReplies.InlineSize() > static_cast<unsigned>(index))
    {
        if (offeredReplies[index] == -1)
        {
            if (IsLogSuppressed())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeDialog.cpp", 0x307, 0x2b,
                           L"RESREF: %ls CHOSE: %ls", conversation->GetResRef().c_str(), L"");
        }
        else
        {
            if (IsLogSuppressed())
            {
                ECLog::Log(
                    static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeDialog.cpp", 0x310, 0x2b,
                    L"RESREF: %ls CHOSE: %ls", conversation->GetResRef().c_str(),
                    conversation->GetLineLocString(*static_cast<int *>(offeredReplies.At(index))).GetText()->c_str());
            }
            LocString line = conversation->GetLineLocString(offeredReplies[index]);
            if (line.GetText()->size() > 0)
                g_clientExoApp->GetJournal()->AddPlayerConversationLine(line.stringId);
        }
        if (!conversation->Advance(offeredReplies[index]))
        {
            MarkFinished();
            return false;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0068DC10
bool GameModeDialog::HandleMessage_SkipDialogMessage(const ::SkipDialogMessage &message)
{
    if (finished || !(inputLockout <= 0.0f))
        return false;
    cancelFade = true;
    if (!lineSkippedOnce)
    {
        Conversation *conv = conversation;
        lineSkippedOnce = true;
        if (conv && (unsigned int)shownLine < (unsigned int)conv->GetLineCount())
            ++skippedCount;
    }
    if (lineCutscene && lineCutscene->state == 3)
    {
        if (lineCutscene->SeekToNextSkipMarker())
            return true;
        lineCutscene->skipped = true;
    }
    if (lineTimer >= 0.0f)
    {
        int line = npcLine;
        Conversation *conv = conversation;
        lineTimer = -1.0f;
        conv->OfferReplies(line);
    }
    ECBase::ECDynArray<unsigned int> *replies = &offeredReplies;
    bool take =
        replies->size() && (*static_cast<int *>(replies->At(0)) == -1 ||
                            conversation->GetLineLocString(*static_cast<int *>(replies->At(0))).GetText()->size() == 0);
    if (take)
        return TakeReply(0);
    cancelFade = false;
    return false;
}

// Vector3::Magnitude (0x00451990, src/Core/Vector3.cpp): its body visible here
// lets VC8 reuse the distance's and the focus name's stack slots in Update, as
// the original does.
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// x, y and z of a position, as a 16-aligned 3-vector (fld/fstp each).
static __forceinline Vector3f PositionXYZ(const Math::Vector4f &p)
{
    return Vector3f(*reinterpret_cast<const Vector3 *>(&p));
}

// The resource name is the caller's temporary, converted from the literal at
// the call.
static __forceinline Renderer::FrameBufferResource *FindEffectResource(Renderer::FrameBufferEffect *effect,
                                                                       const ECBase::ECString &name)
{
    return effect->FindResource(&name);
}

static __forceinline bool CanTakeFinishedCutReply(GameModeDialog *d)
{
    if (d->lineTimer >= 0.0f)
    {
        d->conversation->OfferReplies(d->npcLine);
        d->lineTimer = -1.0f;
        return !d->finished && d->lineHasCut && d->lineCutscene != 0 && d->lineCutscene->IsFinished();
    }
    return true;
}

static __forceinline bool IsSpeakerVoiceFinished(GameModeDialog *d)
{
    CGameObject *gameObject = g_clientExoApp->GetGameObjectById(d->speakerId);
    if (gameObject)
    {
        CCObject *speaker = gameObject->AsObject();
        if (speaker)
        {
            AnimBase *anim = static_cast<SEffectsHolder *>(speaker)->GetAnimation();
            return anim->HasVoice() && anim->IsVoiceFinished();
        }
    }
    return false;
}

// FUNCTION: 0x0068DDD0
void GameModeDialog::Update(float dt)
{
    if (queuedReply != -1)
    {
        TakeReply(queuedReply);
        queuedReply = -1;
    }
    if (!finished)
    {
        inputLockout -= dt;
        CCObject *partner = (CCObject *)GetCameraPartner();
        if (lineHasCut)
        {
            if (partner)
                partner->SetFade(1.0f, false);
            if (lineCutscene)
            {
                if (lineCutscene->IsFinished())
                {
                    if (CanTakeFinishedCutReply(this) && offeredReplies.size() == 1 && !continueWaitsForClick &&
                        (*static_cast<unsigned *>(offeredReplies.At(0)) == -1 ||
                         conversation->GetLineLocString(*static_cast<unsigned *>(offeredReplies.At(0)))
                                 .GetText()
                                 ->size() == 0))
                    {
                        TakeReply(0);
                        inputLockout = 1.0f;
                    }
                }
                if (lineCutscene)
                    lineCutscene->Update(dt);
            }
        }
        else
        {
            bool empty =
                offeredReplies.Count() == 1 &&
                (*static_cast<unsigned *>(offeredReplies.At(0)) == -1 ||
                 conversation->GetLineLocString(*static_cast<unsigned *>(offeredReplies.At(0))).GetText()->size() == 0);
            if (empty)
            {
                if (IsSpeakerVoiceFinished(this))
                {
                    QueueReply(0);
                    inputLockout = 1.0f;
                }
            }
            else
            {
                if (IsSpeakerVoiceFinished(this))
                    InvokeConversationOnNPCLineFinished();
            }
            if (partner)
                partner->SetFade(0.0f, false);
            PlaceDialogueCamera();
            CCObject *obj = g_clientExoApp->GetObjectById(speakerId);
            if (obj != 0 && cameraRig != 0 && depthOfFieldEffect != 0)
            {
                const float distance = Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(
                    &(PositionXYZ(cameraRig->finalPosition) - PositionXYZ(obj->position))));
                Renderer::FrameBufferResource *resource = FindEffectResource(depthOfFieldEffect, L"focus");
                if (resource)
                    dynamic_cast<Renderer::FBFloat32Resource *>(resource)->SetValue(distance);
            }
        }
        if (!finished && lineTimer >= 0.0f)
        {
            lineTimer -= dt;
            if (lineTimer <= 0.0f && conversation)
            {
                conversation->OfferReplies(npcLine);
                lineTimer = -1.0f;
            }
        }
    }
    GameMode::Update(dt);
}

static __forceinline void ExpandMin(Math::Vector4f &dst, const Math::Vector4f &other)
{
    dst.v = _mm_min_ps(dst.v, other.v);
}

static __forceinline void ExpandMax(Math::Vector4f &dst, const Math::Vector4f &other)
{
    dst.v = _mm_max_ps(dst.v, other.v);
}

static __forceinline unsigned int GetObjectId(CGameObject *object)
{
    return object->CGameObject_data.Get();
}

// FUNCTION: 0x0068E250
void GameModeDialog::ShowLine(unsigned int speaker, int line)
{
    static float s_replyLeadSeconds = 0.3f;
    static float s_noVoiceLineSeconds = 1.0f;
    if (depthOfFieldEffect)
    {
        Renderer::FrameBufferEffect *effect = depthOfFieldEffect;
        g_screenFrameBufferEffects.effects.RemoveValue(effect);
    }
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    cameraRig->StartLookAt(-1, &position.v, 0);
    if (!lineHasCut && speakerId != -1)
    {
        CGameObject *gameObject = g_clientExoApp->GetGameObjectById(speakerId);
        if (gameObject)
        {
            CCObject *previous = gameObject->AsObject();
            if (previous)
                static_cast<SEffectsHolder *>(previous)->GetAnimation()->StopVoice(true, cancelFade);
        }
    }
    LocString name;
    LocString text = conversation->GetLineLocString(line);
    CCObject *object = g_clientExoApp->GetObjectById(speaker);
    if (object)
        object->nameAttribute.GetValueAddress()->CopyTo(&name);
    g_clientExoApp->GetJournal()->AddConversationLine(name.stringId, text.stringId);
    shownLine = line;
    speakerId = speaker;
    revertAnim = false;
    if (lineCutscene)
    {
        cameraRig->SetPosition(&cameraRig->finalPosition, 0.0f, 0);
        cameraRig->SetOrientation(&cameraRig->orientation, 0.0f, 0);
        if (lineCutscene)
        {
            delete lineCutscene;
            lineCutscene = 0;
        }
    }
    bool hasVoice = false;
    ECBase::ECString tag(L"");
    ECBase::ECString speakerName(L"");
    if (forced)
    {
        ECBase::ECString display;
        display = *text.GetText();
        ECBase::ECString texture((const wchar_t *)conversation->GetLineSlideShowTexture(line));
        conversationData.picture.Set(texture);
        SetNPCLine(display, false);
    }
    else
    {
        ECBase::ECString texture((const wchar_t *)conversation->GetLineSlideShowTexture(line));
        lineCutscene = conversation->MakeLineCutscene(line);
        if (lineCutscene)
        {
            cameraRig->SetCutscenePlayer(lineCutscene);
            lineHasCut = true;
            lineCutscene->SetStageByTag(ECBase::ECString((const wchar_t *)conversation->GetLineStageName(line)));
            lineCutscene->Start();
            lineCutscene->GetStageBounds(&boundsMin, &boundsMax);
            if (lineCutscene->playUntilVoCompletes && conversation->IsLineNoVOIngame(line))
                lineTimer = s_noVoiceLineSeconds;
            else
            {
                float runtime = lineCutscene->runTime;
                lineTimer = runtime;
            }
        }
        else
        {
            lineHasCut = false;
            conversation->AddParticipant(speaker);
            CCCreature *partner = static_cast<CCCreature *>(GetCameraPartner());
            if (partner)
                conversation->AddParticipant(GetObjectId(partner));
            conversation->RemoveMarkedParticipants();
            conversation->ReleaseAllParticipants(false);
            CCCreature *creature = 0;
            if (object)
                creature = object->GetCreature();
            if (partner)
            {
                partner->SetLookAtTarget(speaker, 1);
                partner->GetLookAt()->Enable();
                partner->GetLookAt()->ClearEyeOffsetRotation();
                partner->GetLookAt()->keepEyeOffsetRotation = true;
            }
            if (creature && partner)
            {
                creature->SetLookAtTarget(GetObjectId(partner), 1);
                creature->GetLookAt()->Enable();
                creature->GetLookAt()->ClearEyeOffsetRotation();
                LookAt *creatureLookAt = creature->GetLookAt();
                creatureLookAt->keepEyeOffsetRotation = true;
            }
            g_screenFrameBufferEffects.Add(depthOfFieldEffect, 1);
            PlaceDialogueCamera();
            do
                g_lodManager.Update(1000.0f);
            while (g_lodManager.updatePending);
            if (object)
            {
                CClientExoApp *app = g_clientExoApp;
                if (creature && app)
                {
                    CCModule *module = app->GetModule();
                    if (module)
                    {
                        CScriptEvent *ev = new CScriptEvent();
                        ev->type = ScriptConst::EVENT_TYPE_CREATURE_ENTERS_DIALOGUE;
                        ev->creator = GetObjectId(creature);
                        ev->SetObject(0, GetObjectId(creature));
                        ev->target = GetObjectId(module);
                        unsigned int target = GetObjectId(module);
                        unsigned int caller = GetObjectId(creature);
                        AIMaster *ai = app->aiMaster;
                        ai->DeliverNow(caller, target, 10, ev);
                    }
                }
                speakerName = *object->nameAttribute.GetValueAddress()->GetText();
                ECBase::ECString faceAnim, faceGroup, eventPath;
                ECBase::ECString bank((const wchar_t *)conversation->GetVOBank());
                faceAnim = bank;
                Conversation::BuildVoiceOverName(text.stringId, bank, &eventPath, &faceGroup);
                faceAnim = faceGroup;
                if (!conversation->IsLineNoVOIngame(line))
                {
                    int nonZero = (EclipseGame::Get()->captureFrameRate != 0.0f) ? 1 : 0;
                    object->GetAnimation()->PlayVoice(faceAnim, faceGroup, eventPath, (unsigned char)nonZero == 0,
                                                      false, 0);
                }
                hasVoice = object->GetAnimation()->HasVoice();
                if (conversation->IsLineNoVOIngame(line))
                    lineTimer = s_noVoiceLineSeconds;
                else
                    lineTimer = object->GetAnimation()->GetVoiceLength();
                int animation = reinterpret_cast<ConversationLine *>(conversation)->GetAnimation(line);
                if (animation != -1)
                    object->Play(animation, 1.0f, -2.0f, 1);
                revertAnim = reinterpret_cast<ConversationLine *>(conversation)->GetRevertAnim(line);
                tag = object->tagText;
                CCObject *other = static_cast<CCObject *>(GetCameraPartner());
                if (other)
                {
                    position.x = object->position.x;
                    position.y = object->position.y;
                    position.z = object->position.z;
                    Math::Vector4f otherPosition;
                    otherPosition.x = other->position.x;
                    otherPosition.y = other->position.y;
                    otherPosition.z = other->position.z;
                    boundsMin.v = position.v;
                    ExpandMin(boundsMin, otherPosition);
                    boundsMax.v = position.v;
                    ExpandMax(boundsMax, otherPosition);
                    boundsMin.x -= 1.0f;
                    boundsMin.y -= 1.0f;
                    boundsMax.x += 1.0f;
                    boundsMax.y += 1.0f;
                }
            }
            else
            {
                ECBase::ECString::Format(&speakerName, L"Missing - %ls",
                                         (const wchar_t *)conversation->GetLineSpeakerTag(line));
                conversation->OnMissingSpeaker(line);
            }
            ECBase::ECString display;
            display = *text.GetText();
            SetNPCLine(display, hasVoice);
            if (IsLogSuppressed())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeDialog.cpp", 0x54a, 0x2b,
                           L"RESREF: %ls STATEMENT (%ls): %ls", conversation->GetResRef().c_str(), tag.c_str(),
                           text.GetText()->c_str());
        }
    }
    lineTimer -= s_replyLeadSeconds;
    lineTimer = lineTimer > 0.0f ? lineTimer : 0.0f;
    lineSkippedOnce = false;
    f234 = 0;
}

// FUNCTION: 0x0068ECC0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0068ED40
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(
    ECBase::ECDynArray<Response *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0068EDC0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0068EDE0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0068EE10
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> >::GetValue()
{
    Response **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0068EE70 ConversationData::~ConversationData
void EmitConversationDataDestructor(ConversationData *object)
{
    object->ConversationData::~ConversationData();
}

// FUNCTION: 0x0068EF10
GameModeDialog::~GameModeDialog()
{
    CutscenePlayer *p = lineCutscene;
    if (p != 0)
    {
        delete p;
        lineCutscene = 0;
    }
    if (depthOfFieldEffect != 0)
    {
        delete depthOfFieldEffect;
        depthOfFieldEffect = 0;
    }
}

// FUNCTION: 0x0068F0C0
Messages::ClassInfo *GameModeDialog::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0068F0F0
void GameModeDialog::RegisterHandler_SelectResponseMessage()
{
    SelectResponseHandler *h = new SelectResponseHandler();
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0)
    {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectResponseMessage::s_classInfo, h);
}

// FUNCTION: 0x0068F1F0
void GameModeDialog::RegisterHandler_SkipDialogMessage()
{
    Handler_0x0068F1F0 *h = new Handler_0x0068F1F0();
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0)
    {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipDialogMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SkipDialogMessage::s_classInfo, h);
}

// FUNCTION: 0x0068F280
void GameModeDialog::RegisterMessageHandlers()
{
    GameModeDialog *self = (GameModeDialog *)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
    self = (GameModeDialog *)MessageRegistry::Get();
    self->RegisterHandler_SkipDialogMessage();
}

// FUNCTION: 0x0068F2A0
void GameModeDialog::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        ((GameModeDialog *)MessageRegistry::Get())->RegisterHandler_SelectResponseMessage();
        ((GameModeDialog *)MessageRegistry::Get())->RegisterHandler_SkipDialogMessage();
    }
}

// FUNCTION: 0x0068F420
void GameModeDialog::ResetConversationState()
{
    lineTimer = 0.0f;
    revertAnim = false;
    ownerId = -1;
    shownLine = -1;
    speakerId = -1;
    offeredReplies.Clear(false);
    continueWaitsForClick = false;
    lineHasCut = false;
    skippedCount = 0;
    watchedCount = 0;
}

// FUNCTION: 0x0068F470
void GameModeDialog::AbortConversation()
{
    if (lineCutscene)
    {
        CutscenePlayer *cs = lineCutscene;
        cs->~CutscenePlayer();
        ::operator delete(cs);
        lineCutscene = 0;
    }
    CCObject *obj = g_clientExoApp->GetCreatureById(ownerId);
    if (obj)
        obj->ResumeEffects();
    if (conversation)
    {
        ECBase::ECString result;
        ECBase::ECString::Format(&result, L"%ls_S%u_W%u",
                                 conversation->GetResRef().Left(conversation->GetResRef().find(L'.', 0)).c_str(),
                                 skippedCount, watchedCount);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x44534b50, &result, 0);
    }
    ResetConversationState();
    if (lineCutscene)
    {
        CutscenePlayer *cs = lineCutscene;
        cs->~CutscenePlayer();
        ::operator delete(cs);
        lineCutscene = 0;
    }
    MarkFinished();
}

// FUNCTION: 0x0068F640
void GameModeDialog::EndConversation(Conversation *conversation)
{
    finished = true;
    if (pendingConversation == conversation)
    {
        pendingConversation = 0;
        return;
    }
    if (this->conversation == conversation)
    {
        this->conversation = 0;
    }
    ResetConversationState();
    if (guiShown != false)
    {
        g_clientExoApp->guiSystem->CloseConversation();
        guiShown = false;
    }
    MarkFinished();
}

// FUNCTION: 0x0068F6B0
void GameModeDialog::DeactivateHostiles()
{
    ClientAIMaster *master = g_clientExoApp->clientAIMaster;
    ECBase::ECList<unsigned int>::Cursor cursor;
    unsigned int id = *master->objectIds.GetFirst(&cursor);
    while (cursor.second)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(id);
        id = *master->objectIds.GetNext_0xC(&cursor);
        if (obj != 0 && obj->GetCreature() != 0 && obj->GetCreature()->IsDead() == 0)
        {
            CCCreature *creature = obj->GetCreature();
            if (creature->isHostile.Get() && (unsigned char)obj->IsActive())
            {
                obj->SetActive(false);
                deactivatedHostiles.push_back(obj->CGameObject_data.Get());
            }
        }
    }
}

// FUNCTION: 0x0068F7A0
void GameModeDialog::ReactivateHostiles()
{
    ECBase::ECDynArray<unsigned int> &hostiles = deactivatedHostiles;
    const unsigned count = hostiles.size();
    for (unsigned i = 0; i < count; ++i)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(hostiles[i]);
        if (obj)
        {
            obj->SetActive(true);
        }
    }
    hostiles.Clear(false);
}

// FUNCTION: 0x0068F820
void GameModeDialog::AddKeptCreature(unsigned int creatureId)
{
    keptCreatures.push_back(creatureId);
}

// FUNCTION: 0x0068F950 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0068F9D0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0068FA70
void GameModeDialog::InitDepthOfField()
{
    struct DepthOfFieldSetup
    {
        ECBase::ECDynArray<Renderer::FrameBufferEffect *> effects;
        float value;
        GameModeDialog *owner;
        __forceinline DepthOfFieldSetup(GameModeDialog *p) : effects((owner = p, 0))
        {
        }
    } setup(this);
    if (Renderer::LoadFrameBufferEffects(s_depthOfFieldEffectName, &setup.effects) != 0)
    {
        depthOfFieldEffect = setup.effects[0];
        setup.effects.RemoveAt(0);
        setup.effects.DeleteAll(false);
        if (depthOfFieldEffect != 0)
        {
            depthOfFieldEffect->SetEnabled(true);
            int focusRow = -1;
            C2DASource *focus = g_rules->gdaStore->FindTable(0xcb);
            int focusColumn = focus->FindColumn(ECBase::ECString(L"FocusDistance").ToLowerAscii().Crc32());
            for (int row = 0; row < focus->vf14(); ++row)
            {
                float distance;
                if (focus->GetFloatByIndices(row, focusColumn, &distance) && distance < 0.0f)
                {
                    focusRow = row;
                    break;
                }
            }
            C2DASource *params = g_rules->gdaStore->FindTable(0xcc);
            int paramColumn = params->FindColumn(ECBase::ECString(L"Parameter").ToLowerAscii().Crc32());
            ECBase::ECString name;
            for (int row = 0; row < params->vf14(); ++row)
            {
                if (params->GetStringByIndices(row, paramColumn, &name))
                {
                    bool found = focus->GetFloatByIndices(focusRow, focus->FindColumn(name.ToLowerAscii().Crc32()),
                                                          &setup.value);
                    if (found)
                    {
                        Renderer::FrameBufferResource *res = setup.owner->depthOfFieldEffect->FindResource(&name);
                        if (res != 0)
                        {
                            dynamic_cast<Renderer::FBFloat32Resource *>(res)->SetValue(setup.value);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0068FDA0
bool GameModeDialog::AcceptData(void *data)
{
    GameModeData *src = static_cast<GameModeData *>(data);
    GameModeDialogData *r = reinterpret_cast<GameModeDialogData *>(src->vf0C());
    if (r == 0)
    {
        src->FreeContents();
        return false;
    }
    Conversation *c = r->conversation;
    pendingConversation = c;
    if (c != 0)
    {
        // The dialog data already stores the flag as a boolean byte.
        memcpy(&forced, &r->force, sizeof(forced));
        if (!c->Start() && !forced)
        {
            pendingConversation->PlayStartLine();
            ResetConversationState();
            CutscenePlayer *p = lineCutscene;
            if (p != 0)
            {
                p->~CutscenePlayer();
                ECMemory::Free(p);
                lineCutscene = 0;
            }
            pendingConversation = 0;
            finished = true;
            return false;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0068FE40
void GameModeDialog::Enter()
{
    g_graphics->BeginPillarbox();
    npcLine = 0;
    conversation = pendingConversation;
    pendingConversation = 0;
    cancelFade = false;
    GameMode::Enter();
    if (!conversation->PlayStartLine())
    {
        ResetConversationState();
        CutscenePlayer *p = lineCutscene;
        if (p != 0)
        {
            p->~CutscenePlayer();
            ::operator delete(p);
            lineCutscene = 0;
        }
        finished = true;
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party->RemoveMembersAreaEntries();
    }
    GameModes::ClearType2EffectVisualsInArea();
    cameraRig->SetCollisionMode(0, true);
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(false, false);
}

// FUNCTION: 0x0068FF10
ConversationData::ConversationData(GameModeDialog *ownerDialog)
    : npcLine(ECBase::ECString()), picture(ECBase::ECString()), responses(ECBase::ECDynArray<Response *>(0)),
      responsesReady(false), hasVO(false)
{
    owner = ownerDialog;
    AddNamedMember(L"NPCLine", &npcLine);
    AddNamedMember(L"Responses", &responses);
    AddNamedMember(L"ResponsesReady", &responsesReady);
    AddNamedMember(L"Picture", &picture);
    AddNamedMember(L"HasVO", &hasVO);
    SmartData::TokenManager::Get()->RegisterToken(L"Conversation", this);
}

// FUNCTION: 0x006902A0
inline __declspec(noinline) Messages::ClassInfo *ConversationData::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// FUNCTION: 0x00690300
Messages::ClassInfo *ConversationData::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00690310
void ConversationData::RegisterHandler_SelectResponseMessage()
{
    ConversationSelectResponseHandler *handler =
        (ConversationSelectResponseHandler *)::operator new(sizeof(ConversationSelectResponseHandler));
    if (handler)
    {
        handler->ConversationSelectResponseHandler::MemberFunctionMessageHandler();
        handler->SetHandlerFn(&ConversationData::HandleMessage_SelectResponseMessage);
    }
    else
    {
        handler = 0;
    }
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0)
    {
        SelectResponseMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &SelectResponseMessage::s_classInfo,
                                                        handler);
}

// FUNCTION: 0x00690390
void ConversationData::RegisterMessageHandlers()
{
    ConversationData *self = (ConversationData *)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
}

// From src/Conversation/0x006903A0_ConversationData_RegisterClass.cpp

// FUNCTION: 0x006903A0
void ConversationData::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        ((ConversationData *)MessageRegistry::Get())->RegisterHandler_SelectResponseMessage();
    }
}

// FUNCTION: 0x006903F0
ConversationData::ConversationData(const ConversationData &src)
    : SmartObject(), npcLine(src.npcLine), picture(ECBase::ECString()), responses(src.responses),
      responsesReady(src.responsesReady), hasVO(src.hasVO)
{
    owner = src.owner;
    AddNamedMember(L"NPCLine", &npcLine);
    AddNamedMember(L"Responses", &responses);
    AddNamedMember(L"ResponsesReady", &responsesReady);
    AddNamedMember(L"HasVO", &hasVO);
}

// FUNCTION: 0x00690670
void ConversationData::AddResponse(const ECBase::ECString &text, int icon)
{
    responses.GetValueAddress()->push_back(new Response(text, icon));
}

// FUNCTION: 0x00690700
void ConversationData::ClearResponses()
{
    responses.GetValueAddress()->DestroyAll(0);
    responsesReady.Set(false);
}

// FUNCTION: 0x006907A0
SmartData::SmartObject *ConversationData::Clone()
{
    return new ConversationData(*this);
}

// FUNCTION: 0x00690810
void GameModeDialog::AddResponse(int reply_index)
{
    LocString text;
    CopyReplyText(conversation, reply_index, text);
    if (text.GetText()->size() != 0)
    {
        WideStringStream ss;
        int icon = conversation->GetLineIcon(reply_index);
        if (icon > 0)
        {
            *(ss << "(").ResetWideStringStream(GetReplyIconLabel(icon)) << ") ";
        }
        ss.ResetWideStringStream(*text.GetText());
        conversationData.AddResponse(ss.str(), icon);
        if (IsLogSuppressed())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x584, 0x2b,
                       L"RESREF: %ls REPLY: %ls", conversation->GetResRef().c_str(), ss.str().c_str());
    }
    else if (continueWaitsForClick)
    {
        static LocString s_continueText(0x2c3aa);
        conversationData.AddResponse(*s_continueText.GetText(), 0);
    }
    else
    {
        conversationData.AddResponse(g_emptyString, 0);
    }
}

// A list element's reference, built in place as the call's temporary.
static __forceinline void ReadListStruct(Gff4::StructReader *out, Gff4::ImageHeader *image, unsigned int size,
                                         int offset, unsigned int type)
{
    Gff4::GenericRef ref;
    ref.block = (Gff4::Block *)image;
    ref.imageSize = size;
    ref.a = offset;
    ref.typeIndex = type;
    ref.GetStructReader((unsigned int *)out);
}

// FUNCTION: 0x00690B70
void GameModeDialog::ShowResponses(std::vector<unsigned int> *replies, bool continueWaits)
{
    ECBase::ECDynArray<unsigned int> &ids = *static_cast<ECBase::ECDynArray<unsigned int> *>(replies);
    conversationData.ClearResponses();
    offeredReplies.operator=(ids);
    continueWaitsForClick = continueWaits;
    if (lineCutscene != 0 && !lineCutscene->playUntilVoCompletes)
    {
        continueWaitsForClick = false;
    }
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    for (; i < replies->size(); ++i)
    {
        if (ids[i] == 0xffffffff)
        {
            break;
        }
        unsigned int id = ids[i];
        unsigned char ok;
        {
            unsigned char fallback = 0;
            Gff4::StructReader root;
            conversation->dlgImage.GetRootStructReader(&root);
            Gff4::TemplateView lineView;
            Gff4::Field *field = root.GetTemplateView(&lineView)->FindFieldById(Gff4::FieldId::ConversationLineList);
            int ofs;
            const unsigned int *entries;
            Gff4::ImageHeader *gImage;
            unsigned int gSize;
            if (field == 0 || (memcpy(&ofs, root.dataPtr + field->offset, sizeof(ofs)), ofs == -1))
            {
                entries = 0;
                gImage = 0;
                gSize = 0;
            }
            else
            {
                const int dataBase = root.image->dataBase;
                entries =
                    reinterpret_cast<const unsigned int *>(reinterpret_cast<const char *>(root.image) + ofs + dataBase);
                gImage = root.image;
                gSize = root.imageSize;
            }
            int offset = entries[id * 2 + 2];
            _ReadBarrier();
            Gff4::StructReader sub;
            ReadListStruct(&sub, gImage, gSize, offset, static_cast<unsigned short>(entries[id * 2 + 1]));
            Gff4::TemplateView replyView;
            Gff4::Field *fastPath =
                sub.GetTemplateView(&replyView)->FindFieldById(Gff4::FieldId::ConversationLineFastPath);
            ok = sub.ReadByte(fastPath, &fallback);
        }
        if (ok != 0)
        {
            AddResponse(ids[i]);
            int response = offeredReplies[i];
            for (unsigned int k = i; k > 0; k--)
            {
                offeredReplies[k] = offeredReplies[k - 1];
            }
            offeredReplies[0] = response;
            found = i;
            break;
        }
    }
    i = 0;
    for (; i < replies->size(); ++i)
    {
        if (i != found)
        {
            AddResponse(ids[i]);
        }
    }
    conversationData.responses.NotifyObservers();
    conversationData.responsesReady.Set(true);
}

// FUNCTION: 0x00690E70
GameModeDialog::GameModeDialog(int arg1, void *camera)
    : GameMode(arg1, camera), conversationData(this), speakerId(-1),
      savedCameraOrientation(InitialPosition(savedCameraPosition), 0, 0, 1), savedCameraFov(90.0f), offeredReplies(0),
      continueWaitsForClick(false), deactivatedHostiles(0), conversation(0), pendingConversation(0), lineCutscene(0),
      lineHasCut(false), forced(false), cameraOrientation220(InitialPosition(cameraPosition210), 0, 0, 1),
      wasPaused(false), queuedReply(-1), finished(false), began(false), npcLine(0), lineTimer(0.0f), revertAnim(false),
      cancelFade(false), depthOfFieldEffect(0),
      keptCreatures((InitialPosition(boundsMin), InitialPosition(boundsMax), 0)), syncPtr(0), leaving(false),
      lineSkippedOnce(false), skippedCount(0), watchedCount(0)
{
    modeNumber = ScriptConst::GM_DIALOG;
    guiShown = false;
    disablesSaving = 1;
    enablesSaving = 0;
    InitDepthOfField();
}

// FUNCTION: 0x006910D0
void GameModeDialog::Leave(int arg)
{
    // Both blocks share one 4-byte stack temporary in the original binary.
    union {
        Renderer::FrameBufferEffect *effect;
        int inputModeOut;
    } slot;
    leaving = true;
    g_graphics->EndPillarbox();
    CutscenePlayer *p = lineCutscene;
    if (p != 0)
    {
        delete p;
        lineCutscene = 0;
    }
    queuedReply = -1;
    if (depthOfFieldEffect != 0)
    {
        slot.effect = depthOfFieldEffect;
        g_screenFrameBufferEffects.effects.RemoveValue(slot.effect);
    }
    conversationData.picture.Set("");
    if (g_clientExoApp != 0 && g_clientExoApp->GetParty() != 0)
    {
        g_clientExoApp->GetParty()->CatchUpMembers();
    }
    g_clientExoApp->guiSystem->CloseSlideshow();
    g_clientExoApp->guiSystem->CloseConversation();
    guiShown = false;
    if (began)
    {
        began = false;
        ReactivateHostiles();
        DeactivateDialogInputMode(&slot.inputModeOut, L"GameModeDialog");
        cameraRig->ClearBehaviours();
        cameraRig->SetPosition(&savedCameraPosition, 0.0f, 0);
        cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
        cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
        g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    }
    if (conversation != 0)
    {
        SoundManager::Get()->UnloadProject(&soundProjectName, 0);
        Conversation *c = conversation;
        if (c != 0)
        {
            delete c;
            conversation = 0;
        }
    }
    boundsMin.v = Math::Vector4f(0.0f, 0.0f, 0.0f).v;
    boundsMax.v = Math::Vector4f(0.0f, 0.0f, 0.0f).v;
    ECBase::ECDynArray<unsigned int> &kept = keptCreatures;
    for (unsigned int i = 0; i < keptCreatures.size(); ++i)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(*kept.GetOrDefault(i));
        if (obj)
        {
            CCCreature *creature = obj->GetCreature();
            if (creature)
            {
                MovementPath *movement = creature->Movement();
                if (movement)
                    movement->inTheWayTimerMs = 0;
            }
        }
    }
    if (arg == ScriptConst::GM_INVALID)
    {
        syncPtr = (Animation::AnimationTree *)0;
    }
    if (wasPaused)
    {
        g_clientExoApp->SetPaused(true, false);
    }
    GameMode::Leave(arg);
    leaving = false;
}

Messages::ClassInfo GameModeDialog::s_classInfo = {-1, 0};

static __forceinline void ActivateMode(const int &slot, const ECBase::ECString &name)
{
    InputModes::Get()->Activate(const_cast<int *>(&slot), name);
}

// FUNCTION: 0x006913E0
bool GameModeDialog::BeginConversation()
{
    if (conversation == 0)
    {
        return false;
    }
    ResetConversationState();
    if (lineCutscene != 0)
    {
        delete lineCutscene;
        lineCutscene = 0;
    }
    conversationName = conversation->GetResRef();
    ObjectId owner = conversation->ownerId;
    ownerId = owner;
    areaResRef = g_emptyString;
    conversationData.SetTextAndHasVO(L"", 1);
    conversationData.ClearResponses();

    _mm_store_ps(&savedCameraPosition.x, _mm_load_ps(&cameraRig->GetFinalPosition().x));
    savedCameraOrientation = cameraRig->GetOrientation();
    savedCameraFov = cameraRig->GetFOV();

    g_clientExoApp->GetJournal()->BeginConversationRecord();
    PlaceDialogueCamera();

    CCCreature *controlled = static_cast<CCCreature *>(GetControlledCreature());
    if (controlled != 0)
    {
        MovementController *mc = &controlled->movementController;
        mc->SetState(0);
    }

    ConversationData *dataPtr = &conversationData;
    dataPtr->RegisterClass();

    if (forced)
    {
        g_clientExoApp->guiSystem->ShowSlideshow();
    }
    else
    {
        g_clientExoApp->guiSystem->ShowConversation();
        ECBase::ECString treeName;
        int dot = conversationName.Find(L".dlg", 0);
        if (dot == -1)
        {
            treeName = conversationName + L".dlb";
        }
        else
        {
            treeName = conversationName.Left(dot) + L".dlb";
        }
        syncPtr = Animation::AnimationManager::Get()->GetTree(treeName);
    }

    guiShown = true;
    DeactivateHostiles();
    ActivateMode(0, L"GameModeDialog");
    inputLockout = 0.0f;
    finished = false;
    began = true;

    CCObject *partner = (CCObject *)GetCameraPartner();
    if (partner != 0)
    {
        CCCreature *speaker = g_clientExoApp->GetCreatureById(ownerId);
        if (speaker != 0)
        {
            speaker->ForScript_ClearAllCommands(1, 1);
            speaker->Play(1, 1.0f, -1.0f, 1);
            MovementController *mc = &speaker->movementController;
            mc->HardStop();
            Math::Vector4f diff(_mm_sub_ps(partner->position.v, speaker->position.v));
            Math::Vector4f dir;
            mc->SetDesiredFacing((float *)Vector3::Normalized((Vector3 *)&dir, (const Vector3 *)&diff));
        }
        if (partner->GetArea() != 0 && partner->GetArea()->AsArea() != 0)
        {
            partner->GetArea()->GetResRef().ToString(&areaResRef);
        }
    }

    g_clientExoApp->gameModeController->ShowRoofsForScene(false);
    soundProjectName = conversationName;
    unsigned int dot2 = conversationName.rfind(L'.');
    if (dot2 != (unsigned int)-1)
    {
        soundProjectName = soundProjectName.CheckedSubstring(0, dot2);
    }
    SoundManager::Get()->LoadProject(&soundProjectName, 0);
    return true;
}

// FUNCTION: 0x006918F0
GameModeDialog::GameModeDialog(const GameModeDialog &other)
    : GameMode(other), conversationData(other.conversationData), speakerId(other.speakerId), ownerId(other.ownerId),
      shownLine(other.shownLine), savedCameraOrientation(CopyPosition(savedCameraPosition, other.savedCameraPosition,
                                                                      other.savedCameraOrientation)),
      savedCameraFov(other.savedCameraFov), offeredReplies(other.offeredReplies),
      continueWaitsForClick(other.continueWaitsForClick), deactivatedHostiles(other.deactivatedHostiles),
      conversation(other.conversation), pendingConversation(other.pendingConversation),
      conversationName(other.conversationName), soundProjectName(other.soundProjectName),
      lineCutscene(other.lineCutscene), lineHasCut(other.lineHasCut), forced(other.forced),
      cameraOrientation220(CopyPosition(cameraPosition210, other.cameraPosition210, other.cameraOrientation220)),
      f230(other.f230), f234(other.f234), wasPaused(other.wasPaused), areaResRef(other.areaResRef),
      queuedReply(other.queuedReply), inputLockout(other.inputLockout), idMap25C(other.idMap25C),
      idMap28C(other.idMap28C), finished(other.finished), guiShown(other.guiShown), began(other.began),
      npcLine(other.npcLine), lineTimer(other.lineTimer), revertAnim(other.revertAnim), cancelFade(other.cancelFade),
      depthOfFieldEffect(other.depthOfFieldEffect),
      keptCreatures((CopyPosition(boundsMin, other.boundsMin, 0), CopyPosition(boundsMax, other.boundsMax, 0),
                     other.keptCreatures)),
      syncPtr(other.syncPtr), leaving(other.leaving), lineSkippedOnce(other.lineSkippedOnce),
      skippedCount(other.skippedCount), watchedCount(other.watchedCount)
{
}

// FUNCTION: 0x00691C80
SmartData::SmartObject *GameModeDialog::Clone()
{
    return new GameModeDialog(*this);
}

// FUNCTION: 0x00691CF0
ECBase::ECString CutscenePlayer::GetEndScript()
{
    return endScript;
}

// From src/GameModes/0x00691D20_GameModeCutscene_AcceptData.cpp
// FUNCTION: 0x00691D20
bool GameModeCutscene::AcceptData(void *data)
{
    GameModeData *src = static_cast<GameModeData *>(data);
    GameModeCutsceneData *request = reinterpret_cast<GameModeCutsceneData *>(src->vf08());
    if (request == 0)
    {
        src->FreeContents();
        return false;
    }
    CutscenePlayer *p = request->player4;
    pendingPlayer = p;
    if (p == 0)
        return false;
    return true;
}

// FUNCTION: 0x00691D60
bool GameModeCutscene::HandleMessage_SkipCutsceneMessage(void *m)
{
    if (player != 0)
    {
        if (!skipTelemetrySent)
        {
            ECBase::ECString text;
            float v = player->accumulator;
            ECBase::ECString::Format(&text, L"%f", (double)v);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4d54494d, &text, 0);
            skipTelemetrySent = true;
        }
        bool found = player->SeekToNextSkipMarker();
        if (!found)
        {
            player->skipped = true;
            player->Skip();
        }
    }
    return true;
}

// From src/GameModes/0x00691E70_GameModeCutscene_SetLodBandEdges.cpp
// FUNCTION: 0x00691E70
void GameModeCutscene::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, 19.0f, 1e+01f);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, 39.0f, 1e+01f);
    g_lodManager.skipDistanceScale = false;
}

// From src/GameModes/0x00691EE0_GameModeCutscene_HasActor.cpp
// FUNCTION: 0x00691EE0
bool GameModeCutscene::HasActor(unsigned int objectId)
{
    return player != 0 && player->IsObjectBound(objectId);
}

// From src/GameModes/0x00691F10_GameModeCutsceneData_FreeContents.cpp
// FUNCTION: 0x00691F10
void GameModeCutsceneData::FreeContents()
{
    CutscenePlayer *p = player4;
    if (p)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        player4 = 0;
    }
}

// FUNCTION: 0x00691F40
void GameModeCutscene::MarkFinished()
{
    CameraRig *rig = cameraRig;
    Math::Vector4f pos;
    pos.x = rig->finalPosition.x;
    pos.y = rig->finalPosition.y;
    pos.z = rig->finalPosition.z;
    Quaternion q;
    q.x = rig->orientation.x;
    q.y = rig->orientation.y;
    q.z = rig->orientation.z;
    q.w = rig->orientation.w;
    float fov = rig->fieldOfViewDegrees;
    rig->SetPosition(&pos, 0.0f, 0);
    cameraRig->SetOrientation(&q, 0.0f, 0);
    cameraRig->SetFOV(fov, 0.0f, 0);
    finished = true;
}

// FUNCTION: 0x00691FF0
void GameModeCutscene::SetSubtitle(const ECBase::ECString &text, bool hasVO)
{
    if (hasVO)
    {
        if (g_ClientOptions->attr78.Get() <= 0) // SubtitlesLevel option
        {
            subtitleText.Set(L"");
            return;
        }
    }
    subtitleText.Set(text);
}

// FUNCTION: 0x006920B0
void GameModeCutscene::ClearSubtitle(const ECBase::ECString &text)
{
    if (!text.empty())
    {
        if (!(const_cast<ECBase::ECString &>(text) == *subtitleText.GetValueAddress()))
            return;
    }
    subtitleText.Set(L"");
}

// From src/GameModes/0x00692150_GameModeCutsceneData_Create.cpp
// FUNCTION: 0x00692150
void *GameModeCutsceneData::Create(const ECBase::ECString *name)
{
    CutscenePlayer *p = new CutscenePlayer(*name);
    if (p->state == 6)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        return 0;
    }
    return new GameModeCutsceneData(p);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeCutsceneData::vf08()
{
    return reinterpret_cast<int>(this);
}

// FUNCTION: 0x00692200
bool GameModeDialog::ShouldUpdateLod()
{
    Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    return !player->IsPlaying();
}

// Startup-constructed DOF parameter strings adjacent to s_depthOfFieldEffectName (0x00C34F14, 0x00C34F30).
static ECBase::ECString s_conversationDofParameters(L"conversation_dof_parameters");

static ECBase::ECString s_conversationDofValues(L"conversation_dof_values");

// From src/GameModes/0x00692250_GameModeCutscene_GameModeCutscene.cpp
// FUNCTION: 0x00692250
GameModeCutscene::~GameModeCutscene()
{
}

// FUNCTION: 0x006922D0
bool GameModeCutscene::IsFinished()
{
    return finished;
}

// From src/GameModes/0x00692310_GameModeCutscene_GetClassInfo.cpp
// FUNCTION: 0x00692310
Messages::ClassInfo *GameModeCutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00692340
GameModeCutscene::GameModeCutscene(const GameModeCutscene &other)
    : GameMode(other),
      savedCameraOrientation((savedCameraPosition[0] = other.savedCameraPosition[0],
                              savedCameraPosition[1] = other.savedCameraPosition[1],
                              savedCameraPosition[2] = other.savedCameraPosition[2], other.savedCameraOrientation)),
      savedCameraFov(other.savedCameraFov), subtitleText(other.subtitleText), finished(other.finished),
      skipTelemetrySent(other.skipTelemetrySent), player(other.player), pendingPlayer(other.pendingPlayer)
{
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void DeactivateMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Deactivate(&slot, name);
}

// FUNCTION: 0x00692450
void GameModeCutscene::Leave(int arg)
{
    g_graphics->EndPillarbox();
    {
        Math::Vector4f position;
        reinterpret_cast<Vector3 &>(position).CopyXYZ(savedCameraPosition);
        cameraRig->SetPosition(&position, 0.0f, 0);
    }
    cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    ClearSubtitle(L"");
    ECBase::ECString script(player == 0 ? ECBase::ECString() : player->GetEndScript());
    if (player)
    {
        delete player;
        player = 0;
    }
    if (script.size() != 0)
    {
        g_pVirtualMachine->RunScript(&script, -1, 0, -1);
    }
    g_clientExoApp->SetWorldClocksStopped(false);
    g_clientExoApp->guiSystem->CloseConversation();
    ClearToken(L"Cutscene");
    DeactivateMode(L"GameModeCutscene");
    GameModeController::RequestCameraReset(this);
    g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    GameMode::Leave(arg);
    const EclipseGame &game = *EclipseGame::Get();
    if (game.str144.GetLength() > 0)
    {
        EclipseGame::Get()->Shutdown();
    }
}

// From
// src/GameModes/0x00692720_GameModeCutscene_RegisterHandler_SkipCutsceneMessage.cpp
// FUNCTION: 0x00692720
void GameModeCutscene::RegisterHandler_SkipCutsceneMessage()
{
    Handler *h = new Handler();
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0)
    {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SkipCutsceneMessage::s_classInfo, h);
}

// FUNCTION: 0x006927B0
SmartData::SmartObject *GameModeCutscene::Clone()
{
    return (SmartData::SmartObject *)(new GameModeCutscene(*this));
}

// FUNCTION: 0x00692840
GameModeCutscene::GameModeCutscene(int arg1, void *camera)
    : GameMode(arg1, camera), savedCameraOrientation(0.0f, 0.0f, 0.0f, 1.0f), subtitleText(ECBase::ECString())
{
    finished = false;
    skipTelemetrySent = false;
    player = 0;
    pendingPlayer = 0;
    modeNumber = 5;
    disablesSaving = true;
    enablesSaving = false;
    AddNamedMember(L"SubtitleText", &subtitleText);
}

// FUNCTION: 0x00692980
void GameModeCutscene::Enter()
{
    g_graphics->BeginPillarbox();
    int zero = 0;
    finished = false;
    skipTelemetrySent = false;
    player = pendingPlayer;
    pendingPlayer = (CutscenePlayer *)zero;
    GameMode::Enter();
    g_clientExoApp->gameModeController->ShowRoofsForScene(false);
    subtitleText.Set(L"");
    CCCreature *creature = (CCCreature *)GetControlledCreature();
    if (creature != 0)
    {
        creature->movementController.HardStop();
    }
    CopyCameraXYZ(savedCameraPosition, cameraRig->finalPosition);
    CopyCameraOrientation(savedCameraOrientation, cameraRig->orientation);
    float fov = cameraRig->fieldOfViewDegrees;
    savedCameraFov = fov;
    CutscenePlayer *p = player;
    if (p != 0)
    {
        float camFov;
        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
        Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
        p->GetCameraView(&pos, &orient, &camFov);
        cameraRig->SetCutscenePlayer(player);
        cameraRig->SetCollisionMode(0, true);
        g_clientExoApp->SetWorldClocksStopped(true);
        Animation::AnimationManager::Get()->SetPaused(false);
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        Graphics::ISceneInstance *scene = graphics->GetCurrentScene();
        if (scene != 0)
        {
            Physics::PhysicsScene *phys = (Physics::PhysicsScene *)scene->GetPhysicsScene(0);
            if (phys != 0)
            {
                phys->Resume();
            }
        }
        graphics->SetApplicationTimePaused(false);
        player->Start();
    }
    SmartData::TokenManager::Get()->RegisterToken(L"Cutscene", this);
    g_clientExoApp->guiSystem->ShowConversation();
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party->RemoveMembersAreaEntries();
    }
    GameModes::ClearType2EffectVisualsInArea();
    ActivateCutsceneInputMode(L"GameModeCutscene");
}

template <class T> __forceinline T &ArrayAt(ECBase::ECDynArray<T> &a, unsigned int i)
{
    if (i < a.size())
    {
        if (!(i < a.size()))
            _invalid_parameter_noinfo();
        T *result = a.RawFirst();
        _ReadWriteBarrier();
        result += i;
        return *result;
    }
    return ECBase::ECDynArray<T>::s_default;
}

// FUNCTION: 0x00692C60
void GameModeCutscene::Update(float dt)
{
    if (player != 0)
    {
        if (player->Update(dt))
        {
            if (cameraRig != 0)
            {
                CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
                if (area != 0)
                {
                    Graphics::ISceneInstance *scene = area->scene;
                    unsigned int focus = (unsigned int)scene->focusObject;
                    unsigned int obj = (unsigned int)area->RoomAt(&cameraRig->finalPosition);
                    if (focus != obj)
                    {
                        scene->SetFocusObject(obj);
                    }
                    unsigned int count = area->soundObjectIds.size();
                    unsigned int i = 0;
                    if (i < count)
                    {
                        do
                        {
                            unsigned int *q = &ArrayAt(area->soundObjectIds, i);
                            CCObject *o = g_clientExoApp->GetObjectById(*q);
                            if (o != 0 && o->AsSoundObject() != 0)
                            {
                                o->AIUpdate(dt);
                            }
                            ++i;
                        } while (i < count);
                    }
                }
            }
        }
        else
        {
            MarkFinished();
            GameMode::Update(dt);
            return;
        }
    }
    GameMode::Update(dt);
}

// From src/GameModes/0x00692D90_GameModeCutscene_RegisterMessageHandlers.cpp
// FUNCTION: 0x00692D90
void GameModeCutscene::RegisterMessageHandlers()
{
    GameModeCutscene *self = (GameModeCutscene *)MessageRegistry::Get();
    self->RegisterHandler_SkipCutsceneMessage();
}

// FUNCTION: 0x00692DA0
void GameModeCutscene::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeCutscene::RegisterMessageHandlers();
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeCutscene::TakesData()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModeCutscene::RunsWorld()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf7C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf84()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf8C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf78(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf80(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf88(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf90(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf94(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf98(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf9C(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vfA0(int)
{
    return 1;
}

// the exe folds this body with GameModeDialog::UpdateCursorShape (0x0068CD50)
void GameModeCutscene::UpdateCursorShape(float dt)
{
    GameMode::UpdateIdleCursor(dt);
}

// the exe folds this body with GameModeDialog::ShouldUpdateLod (0x00692200)

bool GameModeCutscene::ShouldUpdateLod()
{
    Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    return !player->IsPlaying();
}

// FUNCTION: 0x00AD0FF0 `dynamic initializer for 'DAT_00c34f54''
// FUNCTION: 0x00AD6F60 `dynamic atexit destructor for 'DAT_00c34f54''
MapWithDescriptor DAT_00c34f54((LocString()));
// FUNCTION: 0x00AD1020 `dynamic initializer for 'DAT_00c34f8c''
// FUNCTION: 0x00AD6F70 `dynamic atexit destructor for 'DAT_00c34f8c''
MapWithDescriptor DAT_00c34f8c((LocString()));
// FUNCTION: 0x00AD1050 `dynamic initializer for 'DAT_00c34fc4''
// FUNCTION: 0x00AD6F80 `dynamic atexit destructor for 'DAT_00c34fc4''
MapWithDescriptor DAT_00c34fc4((LocString()));
