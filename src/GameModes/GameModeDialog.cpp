// 0x0068CAE0..0x00691CE0, in executable order. The first calls to Conversation::GetResRef and
// Quaternion::Normalize are in this unit (0x0068DA1B and 0x0068D576). tools/tu_map.py groups both
// with the preceding CCArea object and starts this one at 0x0068CBD0.

#include "PCH/GamePCH.h"

#include "MapWithDescriptor.h"
#include "SmartData/IndexedPointerArrayTraits.h"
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
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include <math.h>
#include "ECBase/ECString.h"
#include "Stage.h"
#include "Quaternion.h"
#include "Math/Vector4f.h"
#include "CGameObject.h"
#include "Graphics/IBaseObject.h"
#include <stdlib.h>
#include "Gff4/ImageView.h"
#include "Gff4/ListPtr.h"
#include "Gff4/GenericListEntry.h"
#include "VC8StringOperations.h"
#include "ConversationFile.h"
#include "AIMaster.h"
#include "MovementController.h"
#include <string>
#include <cstring>
#include "Response.h"
#include "Messages/Private/MessageHandler.h"
#include "SmartData/TokenManager.h"
#include "GameMode.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "Diagnostics.h"
#pragma intrinsic(_ReadBarrier)

extern CRules *g_rules;
extern LodManager g_lodManager;
extern GUI::ScaleformManager *g_scaleformManager;

// DeactivateHostiles constructs its ECList cursor out of line (0x005389F0).
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

MapWithDescriptor DAT_00c34e18((LocString()));
MapWithDescriptor DAT_00c34e50((LocString()));
MapWithDescriptor DAT_00c34e88((LocString()));
MapWithDescriptor DAT_00c34ec0((LocString()));

static ECBase::ECString s_depthOfFieldEffectName(L"da_dof");

static __forceinline void CopyReplyText(Conversation *&conversation, int replyIndex, LocString &text)
{
    if (replyIndex != -1)
        AssignLocString(text, conversation->GetLineLocString(replyIndex));
}

static __forceinline void SendToGUISystem(GUI::InvokeCallbackMessage &message, IGUISystem *system)
{
    Messages::Send(&message, system);
}

Messages::ClassInfo ConversationData::s_classInfo = {-1, 0};

// FUNCTION: 0x0068CAE0
ECBase::ECString Conversation::GetResRef()
{
    return name;
}

// FUNCTION: 0x0068CB00
void Quaternion::Normalize()
{
    const float *p = &x;
    float squaredLength = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        squaredLength += p[i] * p[i];
    }
    if (squaredLength < Math::EPSILON)
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
        return;
    }
    float inv;
    _mm_store_ss(&inv, _mm_rsqrt_ss(_mm_load_ss(&squaredLength)));
    float scale = static_cast<float>((3.0 - inv * inv * squaredLength) * 0.5 * inv);
    x *= scale;
    y = y * scale;
    z = z * scale;
    w = scale * w;
}

// FUNCTION: 0x0068CBD0
void ConversationData::SetTextAndHasVO(const ECBase::ECString &text, bool value)
{
    npcLine.Set(text);
    hasVO.Set(value);
}

// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation *c = this->conversation;
    if (c != 0)
    {
        delete c;
        this->conversation = 0;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GameModeDialogData *GameModeData::vf0C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
GameModeDialogData *GameModeDialogData::vf0C()
{
    return this;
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
    C2DASource *table = g_rules->gdaStore->FindTable(0xca);
    if (table == 0)
    {
        return ECBase::ECString(L"???");
    }
    ECBase::ECString label;
    int stringId = 0;
    table->GetIntByRowId(icon, 0x406341be, &stringId);
    if (stringId != 0)
    {
        label = *LocString(stringId).GetText();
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

// FUNCTION: 0x0068CEE0
GameModeData *GameModeDialogData::Create(unsigned int ownerId, unsigned int targetId, ECBase::ECString *name,
                                         unsigned char force)
{
    Conversation *c = new Conversation();
    if (c != 0)
    {
        if (c->Open(ownerId, targetId, name))
        {
            return new GameModeDialogData(c, force);
        }
    }
    return 0;
}

// FUNCTION: 0x0068CFA0
CCCreature *GameModeDialog::GetHeroCreature()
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

// FUNCTION: 0x0068CFD0
const wchar_t *Conversation::GetVOBank()
{
    const wchar_t *defaultValue = L"";
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    dlgImage.GetRootStructReader(&root);
    Gff4::Field *field = root.GetTemplateView(&tmp)->FindFieldById(Gff4::FieldId::ConversationVOBank);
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
bool GameModeDialog::HandleMessage(const ::SelectResponseMessage &message)
{
    if (finished || !(inputLockout <= 0.0f))
        return false;
    bool take = offeredReplies.size() > static_cast<unsigned>(message.responseIndex) && !continueWaitsForClick &&
                (*offeredReplies.At(message.responseIndex) == -1 ||
                 conversation->GetLineLocString(*offeredReplies.At(message.responseIndex)).GetText()->empty());
    if (!take)
    {
        bool ok = QueueReply(message.responseIndex);
        if (ok)
        {
            GUI::InvokeCallbackMessage cb(L"conversation", L"Conversation.HandleResponseSelection",
                                          ECBase::ECString(static_cast<long>(message.responseIndex), 0));
            SendToGUISystem(cb, g_clientExoApp->guiSystem);
        }
        return ok;
    }
    return false;
}

// FUNCTION: 0x0068D260
bool ConversationData::HandleMessage(const SelectResponseMessage &message)
{
    return owner->HandleMessage(message);
}

// FUNCTION: 0x0068D270
CCCreature *GameModeDialog::GetCameraPartner()
{
    CCCreature *creature = GetControlledCreature();
    bool useHero = true;
    if (creature != 0)
    {
        if (creature->CGameObject_data.Get() != ownerId)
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

// FUNCTION: 0x0068D2A0
Response::Response(const ECBase::ECString &text, int icon) : attrStr(text), attrInt(icon)
{
    AddNamedMember(L"Text", &attrStr);
    AddNamedMember(L"Icon", &attrInt);
}

// FUNCTION: 0x0068D3F0 [thunk]:Response::`vector deleting destructor'

// FUNCTION: 0x0068D400 [thunk]:Response::`vector deleting destructor'

// FUNCTION: 0x0068D410 [thunk]:Response::`vector deleting destructor'

// FUNCTION: 0x0068D420 Response::~Response

static __forceinline Math::Vector4f MultiplyVectorDouble(const Math::Vector4f &a, double b)
{
    return Math::Vector4f(static_cast<float>(a.x * b), static_cast<float>(a.y * b), static_cast<float>(a.z * b));
}

static __forceinline float DialogueNudgeScale()
{
    return 0.00060915947f;
}

// FUNCTION: 0x0068D490 Response::`scalar deleting destructor'

// FUNCTION: 0x0068D4B0
void GameModeDialog::PlaceDialogueCamera()
{
    // The camera snaps: no blend time, default easing, no look-at focus point.
    float seconds = 0.0f;
    int easeKind = 0;
    if (speakerId == -1 || !cameraRig)
        return;
    CCObject *obj = g_clientExoApp->GetObjectById(speakerId);
    if (!obj)
        return;
    CCCreature *creature = obj->GetCreature();
    CCObject *partner = GetCameraPartner();
    Math::Vector4f eye(0.0f, 0.0f, 0.0f);
    Math::Vector4f offset = MultiplyVectorDouble(obj->orientation, 0.9f);
    Math::Vector4f delta, planar;
    if (partner)
    {
        Math::Vector4f scratch;
        Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(obj->orientation),
                                                    Vector3::Elevation(&obj->orientation), 0.0f);
        q.Normalize();
        if (creature)
        {
            Math::Vector4f *(CCCreature::*eyesLocal)(Math::Vector4f *) = &CCCreature::EyesLocal;
            const Math::Vector4f *localEye = (creature->*eyesLocal)(&delta);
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
            offset.v = MultiplyVectorDouble(delta, 0.9f).v;
        }
    }
    Math::Vector4f look(eye.x, eye.y, eye.z - 0.06f);
    __m128 base = _mm_add_ps(obj->position.v, eye.v);
    planar.x = offset.x * 0.9659258f - offset.y * 0.25881904f;
    planar.y = offset.x * 0.25881904f + offset.y * 0.9659258f;
    delta.x = planar.x;
    delta.y = planar.y;
    delta.z = offset.z;
    Math::Vector4f position;
    position.v = _mm_add_ps(base, delta.v);
    cameraRig->SetPosition(&position, seconds, easeKind);
    cameraRig->SetFOV(static_cast<float>(40.0 / g_graphics->GetCurrentScene()->GetCamera()->GetAspectRatio()), seconds,
                      easeKind);
    if (g_clientExoApp)
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area && area->chunkManager_658)
            area->chunkManager_658->streamPoint.v = position.v;
    }
    static float s_nudgeScale = DialogueNudgeScale();
    look.x += planar.x * s_nudgeScale + planar.y * 0.034899496f;
    look.y += planar.y * s_nudgeScale - planar.x * 0.034899496f;
    cameraRig->StartLookAt(obj->CGameObject_data.Get(), &look, 0);
}

// FUNCTION: 0x0068D810
void GameModeDialog::MarkFinished()
{
    CCObject *cam = GetCameraPartner();
    if (cam != 0)
    {
        cam->SetFade(1.0f, false);
    }
    finished = true;
}

// FUNCTION: 0x0068D840
Gff4::StructReader *ConversationFile::GetLine(Gff4::StructReader *out, unsigned int index)
{
    Gff4::StructReader root;
    Gff4::ListPtr buf;
    GetRootStructReader(&root);
    Gff4::ListPtr *list = root.GetListPtrById(&buf, Gff4::FieldId::ConversationLineList);
    Gff4::GenericRef ref;
    Gff4::ImageView source(list->image, list->imageSize);
    // The count precedes the entries, so the type and offset are one and two words past this position.
    const unsigned int *item = list->list + index * (sizeof(Gff4::GenericListEntry) / sizeof(unsigned));
    int offset = item[2];
    ref.image = source.data;
    ref.typeIndex = static_cast<unsigned short>(item[1]);
    ref.a = offset;
    ref.imageSize = source.size;
    ref.GetStructReader(out);
    return out;
}

// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::StructReader *reader = dlgImage.GetLine(&local20, lineIndex);
    Gff4::Field *field = reader->GetTemplateView(&local10)->FindFieldById(Gff4::FieldId::ConversationLineNoVOIngame);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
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
                speaker->GetAnimation()->StopVoice(true, cancelFade);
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
                ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x307, 0x2b, L"RESREF: %ls CHOSE: %ls",
                           conversation->GetResRef().c_str(), L"");
        }
        else
        {
            if (IsLogSuppressed())
            {
                ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x310, 0x2b, L"RESREF: %ls CHOSE: %ls",
                           conversation->GetResRef().c_str(),
                           conversation->GetLineLocString(*offeredReplies.At(index)).GetText()->c_str());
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
bool GameModeDialog::HandleMessage(const ::SkipDialogMessage &message)
{
    if (finished || !(inputLockout <= 0.0f))
        return false;
    cancelFade = true;
    if (!lineSkippedOnce)
    {
        Conversation *conv = conversation;
        lineSkippedOnce = true;
        if (conv && static_cast<unsigned>(shownLine) < static_cast<unsigned>(conv->GetLineCount()))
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
    bool take = replies->size() &&
                (*replies->At(0) == -1 || conversation->GetLineLocString(*replies->At(0)).GetText()->size() == 0);
    if (take)
        return TakeReply(0);
    cancelFade = false;
    return false;
}

// x, y and z of a position, as a 16-aligned 3-vector (fld/fstp each).
static __forceinline Vector3f PositionXYZ(const Math::Vector4f &p)
{
    Vector3f position;
    position.x = p.x;
    position.y = p.y;
    position.z = p.z;
    return position;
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
            AnimBase *anim = speaker->GetAnimation();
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
        CCObject *partner = GetCameraPartner();
        if (lineHasCut)
        {
            if (partner)
                partner->SetFade(1.0f, false);
            if (lineCutscene)
            {
                if (lineCutscene->IsFinished())
                {
                    if (CanTakeFinishedCutReply(this) && offeredReplies.size() == 1 && !continueWaitsForClick &&
                        (*offeredReplies.At(0) == -1 ||
                         conversation->GetLineLocString(*offeredReplies.At(0)).GetText()->size() == 0))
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
            bool empty = offeredReplies.Count() == 1 &&
                         (*offeredReplies.At(0) == -1 ||
                          conversation->GetLineLocString(*offeredReplies.At(0)).GetText()->size() == 0);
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
                const float distance =
                    Vector3::Magnitude(PositionXYZ(cameraRig->finalPosition) - PositionXYZ(obj->position));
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

static __forceinline void ExpandMin(Vector3f &dst, const Math::Vector4f &other)
{
    dst.simd = _mm_min_ps(dst.simd, other.v);
}

static __forceinline void ExpandMax(Vector3f &dst, const Math::Vector4f &other)
{
    dst.simd = _mm_max_ps(dst.simd, other.v);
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
    cameraRig->StartLookAt(-1, &position, 0);
    if (!lineHasCut && speakerId != -1)
    {
        CGameObject *gameObject = g_clientExoApp->GetGameObjectById(speakerId);
        if (gameObject)
        {
            CCObject *previous = gameObject->AsObject();
            if (previous)
                previous->GetAnimation()->StopVoice(true, cancelFade);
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
        ECBase::ECString texture(conversation->GetLineSlideShowTexture(line));
        conversationData.picture.Set(texture);
        SetNPCLine(display, false);
    }
    else
    {
        ECBase::ECString texture(conversation->GetLineSlideShowTexture(line));
        lineCutscene = conversation->MakeLineCutscene(line);
        if (lineCutscene)
        {
            cameraRig->SetCutscenePlayer(lineCutscene);
            lineHasCut = true;
            lineCutscene->SetStageByTag(ECBase::ECString(conversation->GetLineStageName(line)));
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
            CCCreature *partner = GetCameraPartner();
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
                ECBase::ECString bank(conversation->GetVOBank());
                faceAnim = bank;
                Conversation::BuildVoiceOverName(text.stringId, bank, &eventPath, &faceGroup);
                faceAnim = faceGroup;
                if (!conversation->IsLineNoVOIngame(line))
                {
                    const int capturingMovie = GetEclipseGame()->captureFrameRate != 0.0f;
                    object->GetAnimation()->PlayVoice(faceAnim, faceGroup, eventPath,
                                                      static_cast<unsigned char>(capturingMovie) == 0, false, 0);
                }
                hasVoice = object->GetAnimation()->HasVoice();
                if (conversation->IsLineNoVOIngame(line))
                    lineTimer = s_noVoiceLineSeconds;
                else
                    lineTimer = object->GetAnimation()->GetVoiceLength();
                int animation = conversation->GetAnimation(line);
                if (animation != -1)
                    object->Play(animation, 1.0f, -2.0f, 1);
                revertAnim = conversation->GetRevertAnim(line);
                tag = object->tagText;
                CCObject *other = GetCameraPartner();
                if (other)
                {
                    position.x = object->position.x;
                    position.y = object->position.y;
                    position.z = object->position.z;
                    Math::Vector4f otherPosition;
                    otherPosition.x = other->position.x;
                    otherPosition.y = other->position.y;
                    otherPosition.z = other->position.z;
                    boundsMin.simd = position.v;
                    ExpandMin(boundsMin, otherPosition);
                    boundsMax.simd = position.v;
                    ExpandMax(boundsMax, otherPosition);
                    boundsMin.x -= 1.0f;
                    boundsMin.y -= 1.0f;
                    boundsMax.x += 1.0f;
                    boundsMax.y += 1.0f;
                }
            }
            else
            {
                ECBase::ECString::Format(&speakerName, L"Missing - %ls", conversation->GetLineSpeakerTag(line));
                conversation->OnMissingSpeaker(line);
            }
            ECBase::ECString display;
            display = *text.GetText();
            SetNPCLine(display, hasVoice);
            if (IsLogSuppressed())
                ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x54a, 0x2b,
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

// FUNCTION: 0x0068ED30 [thunk]:SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x0068ED40 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName

// FUNCTION: 0x0068EDC0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0068EDE0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0068EE10 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> >::GetValue

// FUNCTION: 0x0068EE50 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x0068EE70 ConversationData::~ConversationData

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

// FUNCTION: 0x0068F090 [thunk]:GameModeDialog::`vector deleting destructor'

// FUNCTION: 0x0068F0A0 [thunk]:GameModeDialog::`vector deleting destructor'

// FUNCTION: 0x0068F0B0 [thunk]:GameModeDialog::`vector deleting destructor'

// FUNCTION: 0x0068F0C0
inline Messages::ClassInfo *GameModeDialog::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0068F0F0 MessageRegistry::RegisterHandler<GameModeDialog,SelectResponseMessage,{GameModeDialog::HandleMessage,0}>

// FUNCTION: 0x0068F1F0 MessageRegistry::RegisterHandler<GameModeDialog,SkipDialogMessage,{GameModeDialog::HandleMessage,0}>

// FUNCTION: 0x0068F280
inline void GameModeDialog::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<GameModeDialog, SelectResponseMessage, &GameModeDialog::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeDialog, SkipDialogMessage, &GameModeDialog::HandleMessage>();
}

// FUNCTION: 0x0068F2A0
inline void GameModeDialog::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        MessageRegistry::Get()
            ->RegisterHandler<GameModeDialog, SelectResponseMessage, &GameModeDialog::HandleMessage>();
        MessageRegistry::Get()->RegisterHandler<GameModeDialog, SkipDialogMessage, &GameModeDialog::HandleMessage>();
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
        delete lineCutscene;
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
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x44534b50, result, 0);
    }
    ResetConversationState();
    if (lineCutscene)
    {
        delete lineCutscene;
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
            if (creature->isHostile.Get() && obj->IsActive())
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

// FUNCTION: 0x0068F840 ECBase::ECDynArray<Response *>::DestroyAll

// FUNCTION: 0x0068F950 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0068F9D0 SmartData::Attribute<ECBase::ECDynArray<Response*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0068FA50 GameModeDialog::`scalar deleting destructor'

// FUNCTION: 0x0068FA70
void GameModeDialog::InitDepthOfField()
{
    ECBase::ECDynArray<Renderer::FrameBufferEffect *> effects(0);
    if (Renderer::LoadFrameBufferEffects(s_depthOfFieldEffectName, &effects) == 0)
        return;
    depthOfFieldEffect = effects[0];
    effects.RemoveAt(0);
    effects.DeleteAll(false);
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
                float value;
                bool found = focus->GetFloatByIndices(focusRow, focus->FindColumn(name.ToLowerAscii().Crc32()), &value);
                if (found)
                {
                    Renderer::FrameBufferResource *res = depthOfFieldEffect->FindResource(&name);
                    if (res != 0)
                    {
                        dynamic_cast<Renderer::FBFloat32Resource *>(res)->SetValue(value);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0068FDA0
bool GameModeDialog::AcceptData(GameModeData *data)
{
    GameModeData *src = data;
    GameModeDialogData *r = src->vf0C();
    if (r == 0)
    {
        src->FreeContents();
        return false;
    }
    Conversation *c = r->conversation;
    pendingConversation = c;
    if (c != 0)
    {
        memcpy(&forced, &r->force, sizeof(forced));
        if (!c->Start() && !forced)
        {
            pendingConversation->PlayStartLine();
            ResetConversationState();
            CutscenePlayer *p = lineCutscene;
            if (p != 0)
            {
                delete p;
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
            delete p;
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

// FUNCTION: 0x00690270 [thunk]:ConversationData::`vector deleting destructor'

// FUNCTION: 0x00690280 [thunk]:ConversationData::`vector deleting destructor'

// FUNCTION: 0x00690290 [thunk]:ConversationData::`vector deleting destructor'

// FUNCTION: 0x006902A0
inline Messages::ClassInfo *ConversationData::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x00690300
inline Messages::ClassInfo *ConversationData::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00690310 MessageRegistry::RegisterHandler<ConversationData,SelectResponseMessage,{ConversationData::HandleMessage,0}>

// FUNCTION: 0x00690390
inline void ConversationData::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<ConversationData, SelectResponseMessage, &ConversationData::HandleMessage>();
}

// FUNCTION: 0x006903A0
inline void ConversationData::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        MessageRegistry::Get()
            ->RegisterHandler<ConversationData, SelectResponseMessage, &ConversationData::HandleMessage>();
    }
}

// FUNCTION: 0x006903D0 ConversationData::`scalar deleting destructor'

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

// FUNCTION: 0x00690730 stdext::_Hash<stdext::_Hmap_traits<unsigned int,int> >::_Hash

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
            ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x584, 0x2b, L"RESREF: %ls REPLY: %ls",
                       conversation->GetResRef().c_str(), ss.str().c_str());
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
static __forceinline void ReadListStruct(Gff4::StructReader *out, Gff4::FileHeader *image, unsigned int size,
                                         int offset, unsigned int type)
{
    Gff4::GenericRef ref;
    ref.image = image;
    ref.imageSize = size;
    ref.a = offset;
    ref.typeIndex = type;
    ref.GetStructReader(out);
}

// FUNCTION: 0x00690B70
void GameModeDialog::ShowResponses(ECBase::ECDynArray<unsigned int> *replies, bool continueWaits)
{
    conversationData.ClearResponses();
    offeredReplies = *replies;
    continueWaitsForClick = continueWaits;
    if (lineCutscene != 0 && !lineCutscene->playUntilVoCompletes)
    {
        continueWaitsForClick = false;
    }
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    for (; i < replies->size(); ++i)
    {
        if ((*replies)[i] == 0xffffffff)
        {
            break;
        }
        unsigned int id = (*replies)[i];
        unsigned char ok;
        {
            unsigned char fallback = 0;
            Gff4::StructReader root;
            conversation->dlgImage.GetRootStructReader(&root);
            Gff4::TemplateView lineView;
            Gff4::Field *field = root.GetTemplateView(&lineView)->FindFieldById(Gff4::FieldId::ConversationLineList);
            int ofs;
            const char *listData;
            Gff4::ImageView source;
            if (field == 0 || (memcpy(&ofs, root.dataPtr + field->offset, sizeof(ofs)), ofs == -1))
            {
                listData = 0;
                source.data = 0;
                source.size = 0;
            }
            else
            {
                listData = root.image->Data() + ofs;
                source.data = root.image;
                source.size = root.imageSize;
            }
            const Gff4::GenericListEntry &entry =
                Gff4::StructReader::ListPointer::EntriesAt<Gff4::GenericListEntry>(listData, 0)[id];
            const int offset = entry.offset;
            _ReadBarrier();
            Gff4::StructReader sub;
            ReadListStruct(&sub, source.data, source.size, offset, entry.type);
            Gff4::TemplateView replyView;
            Gff4::Field *fastPath =
                sub.GetTemplateView(&replyView)->FindFieldById(Gff4::FieldId::ConversationLineFastPath);
            ok = sub.ReadByte(fastPath, &fallback);
        }
        if (ok != 0)
        {
            AddResponse((*replies)[i]);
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
            AddResponse((*replies)[i]);
        }
    }
    conversationData.responses.NotifyObservers();
    conversationData.responsesReady.Set(true);
}

// FUNCTION: 0x00690E70
GameModeDialog::GameModeDialog(GameModeController *arg1, CameraRig *camera)
    : GameMode(arg1, camera), conversationData(this), speakerId(-1), savedCameraPosition(0.0f, 0.0f, 0.0f),
      savedCameraOrientation(0, 0, 0, 1), savedCameraFov(90.0f), offeredReplies(0), continueWaitsForClick(false),
      deactivatedHostiles(0), conversation(0), pendingConversation(0), lineCutscene(0), lineHasCut(false),
      forced(false), cameraPosition210(0.0f, 0.0f, 0.0f), cameraOrientation220(0, 0, 0, 1), wasPaused(false),
      queuedReply(-1), finished(false), began(false), npcLine(0), lineTimer(0.0f), revertAnim(false), cancelFade(false),
      depthOfFieldEffect(0), boundsMin(0.0f, 0.0f, 0.0f), boundsMax(0.0f, 0.0f, 0.0f), keptCreatures(0), syncPtr(0),
      leaving(false), lineSkippedOnce(false), skippedCount(0), watchedCount(0)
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
        Renderer::FrameBufferEffect *effect = depthOfFieldEffect;
        g_screenFrameBufferEffects.effects.RemoveValue(effect);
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
        DeactivateInputMode(0, L"GameModeDialog");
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
    boundsMin = Vector3f();
    boundsMax = Vector3f();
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
        syncPtr = 0;
    }
    if (wasPaused)
    {
        g_clientExoApp->SetPaused(true, false);
    }
    GameMode::Leave(arg);
    leaving = false;
}

Messages::ClassInfo GameModeDialog::s_classInfo = {-1, 0};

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

    CCCreature *controlled = GetControlledCreature();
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
    ActivateInputModeSlot(0, L"GameModeDialog");
    inputLockout = 0.0f;
    finished = false;
    began = true;

    CCObject *partner = GetCameraPartner();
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
            mc->SetDesiredFacing(&Vector3::Normalized(&dir, &diff)->x);
        }
        if (partner->GetArea() != 0 && partner->GetArea()->AsArea() != 0)
        {
            partner->GetArea()->GetResRef().ToString(&areaResRef);
        }
    }

    g_clientExoApp->gameModeController->ShowRoofsForScene(false);
    soundProjectName = conversationName;
    unsigned int dot2 = conversationName.rfind(L'.');
    if (dot2 != ECBase::ECString::npos)
    {
        soundProjectName = soundProjectName.CheckedSubstring(0, dot2);
    }
    SoundManager::Get()->LoadProject(&soundProjectName, 0);
    return true;
}

static __forceinline const Quaternion &CopyCameraTransform(Math::Vector4f &position, const GameModeDialog &source)
{
    position.x = source.savedCameraPosition.x;
    position.y = source.savedCameraPosition.y;
    position.z = source.savedCameraPosition.z;
    return source.savedCameraOrientation;
}

// FUNCTION: 0x006918F0
GameModeDialog::GameModeDialog(const GameModeDialog &other)
    : GameMode(other), conversationData(other.conversationData), speakerId(other.speakerId), ownerId(other.ownerId),
      shownLine(other.shownLine), savedCameraOrientation(CopyCameraTransform(savedCameraPosition, other)),
      savedCameraFov(other.savedCameraFov), offeredReplies(other.offeredReplies),
      continueWaitsForClick(other.continueWaitsForClick), deactivatedHostiles(other.deactivatedHostiles),
      conversation(other.conversation), pendingConversation(other.pendingConversation),
      conversationName(other.conversationName), soundProjectName(other.soundProjectName),
      lineCutscene(other.lineCutscene), lineHasCut(other.lineHasCut), forced(other.forced),
      cameraPosition210(other.cameraPosition210), cameraOrientation220(other.cameraOrientation220), f230(other.f230),
      f234(other.f234), wasPaused(other.wasPaused), areaResRef(other.areaResRef), queuedReply(other.queuedReply),
      inputLockout(other.inputLockout), idMap25C(other.idMap25C), idMap28C(other.idMap28C), finished(other.finished),
      guiShown(other.guiShown), began(other.began), npcLine(other.npcLine), lineTimer(other.lineTimer),
      revertAnim(other.revertAnim), cancelFade(other.cancelFade), depthOfFieldEffect(other.depthOfFieldEffect),
      boundsMin(other.boundsMin), boundsMax(other.boundsMax), keptCreatures(other.keptCreatures),
      syncPtr(other.syncPtr), leaving(other.leaving), lineSkippedOnce(other.lineSkippedOnce),
      skippedCount(other.skippedCount), watchedCount(other.watchedCount)
{
}

// FUNCTION: 0x00691C80
SmartData::SmartObject *GameModeDialog::Clone()
{
    return new GameModeDialog(*this);
}

// the exe folds this body with GameModeCutscene::ShouldUpdateLod (0x00692200)
bool GameModeDialog::ShouldUpdateLod()
{
    Graphics::IMoviePlayer *player = g_graphics->GetMoviePlayer();
    return !player->IsPlaying();
}

// Startup-constructed DOF parameter strings adjacent to s_depthOfFieldEffectName (0x00C34F14, 0x00C34F30).
static ECBase::ECString s_conversationDofParameters(L"conversation_dof_parameters");

static ECBase::ECString s_conversationDofValues(L"conversation_dof_values");

// FUNCTION: 0x00AD0ED0 `dynamic initializer for 'DAT_00c34e18''
// FUNCTION: 0x00AD0F00 `dynamic initializer for 'DAT_00c34e50''
// FUNCTION: 0x00AD0F30 `dynamic initializer for 'DAT_00c34e88''
// FUNCTION: 0x00AD0F60 `dynamic initializer for 'DAT_00c34ec0''
// FUNCTION: 0x00AD0F90 `dynamic initializer for 's_depthOfFieldEffectName''
// FUNCTION: 0x00AD0FB0 `dynamic initializer for 's_conversationDofParameters''
// FUNCTION: 0x00AD0FD0 `dynamic initializer for 's_conversationDofValues''
// FUNCTION: 0x00AD6ED0 `dynamic atexit destructor for 's_depthOfFieldEffectName''
// FUNCTION: 0x00AD6EE0 `dynamic atexit destructor for 's_conversationDofParameters''
// FUNCTION: 0x00AD6EF0 `dynamic atexit destructor for 's_conversationDofValues''
// FUNCTION: 0x00AD6F20 `dynamic atexit destructor for 'DAT_00c34e18''
// FUNCTION: 0x00AD6F30 `dynamic atexit destructor for 'DAT_00c34e50''
// FUNCTION: 0x00AD6F40 `dynamic atexit destructor for 'DAT_00c34e88''
// FUNCTION: 0x00AD6F50 `dynamic atexit destructor for 'DAT_00c34ec0''
