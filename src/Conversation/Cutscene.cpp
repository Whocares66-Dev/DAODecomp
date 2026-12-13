// The original translation unit of the object 0x007CCD70..0x007E45E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Quaternion.h"
#include "EC/Cutscene/Actor/ClipRecord.h"
#include "Bezier.h"
#include "CameraRig.h"
#include "ECMemory/ECMemory.h"
#include "FreeFunctions.h"
#include "Diagnostics.h"
#include "Graphics.h"
#include "Renderer/LightManagerDefault.h"
#include "CProjectileManager.h"
#include "EC/ChunkManager.h"
#include "Gff4/FieldIds.h"
#include "Gff4/GenericRef.h"
#include "Gff4/GenericListEntry.h"
#include "Conversation.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "Stage.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "LodManager.h"
#include "IGUISystem.h"
#include "CCPlaceable.h"
#include "Animation/AnimationManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "WStringMap.h"
#include "GameModeController.h"
#include "GameModeMovie.h"
#include "EC/Cutscene/Actor/ActionAnimateFace.h"
#include "EC/Cutscene/Actor/ActionAutoAdjustHeight.h"
#include "EC/Cutscene/Actor/ActionCameraFOV.h"
#include "EC/Cutscene/Actor/ActionChangeVisibility.h"
#include "EC/Cutscene/Actor/ActionDrawWeapon.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "EC/Cutscene/Actor/ActionJumpToCamera.h"
#include "EC/Cutscene/Actor/ActionJumpToPlace.h"
#include "EC/Cutscene/Actor/ActionLightColor.h"
#include "EC/Cutscene/Actor/ActionLightIntensity.h"
#include "EC/Cutscene/Actor/ActionLightRadius.h"
#include "EC/Cutscene/Actor/ActionLinkToActor.h"
#include "EC/Cutscene/Actor/ActionMakeActiveCamera.h"
#include "EC/Cutscene/Actor/ActionMoveSpline.h"
#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "EC/Cutscene/Actor/ActionPlayMovie.h"
#include "EC/Cutscene/Actor/ActionRotate.h"
#include "EC/Cutscene/Actor/ActionSetFog.h"
#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "EC/Cutscene/Actor/ActionShake.h"
#include "EC/Cutscene/Actor/ActionSkipMarker.h"
#include "EC/Cutscene/Actor/ActionSnapToWalkmesh.h"
#include "EC/Cutscene/Actor/ActionSound.h"
#include "EC/Cutscene/Actor/ActionSpeakLine.h"
#include "EC/Cutscene/Actor/ActionTogglePhysics.h"
#include "CRoom.h"
#include "AnimModelLods.h"
#include "Animation/AnimationTree.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Physics/IPhysicsScene.h"
#include "Pathfinding/World.h"
#include "Location.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "GameModeCutscene.h"
#include "GameModeDialog.h"
#include "Graphics/IMoviePlayer.h"
#include "AnimBaseWield.h"
#include "Clip.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Core/ListQueue.h"
#include "CCModule.h"

// Bezier::SolveParameter epsilon in .rdata (0x00B23124; 0x00B23128 is _EPSILON).
// External linkage keeps the non-COMDAT .rdata constant intact as in DAOrigins.exe.
extern const float kBezierSolveEpsilon = 1e-05f; // 0x00B23124

#pragma intrinsic(_WriteBarrier)
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(fabs)

extern Eclipse::IGraphicsInternal *g_graphics;
extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;
extern LodManager g_lodManager;
extern const unsigned int DAT_00AF0468;
extern const unsigned int DAT_00AF046C;
extern float g_shadowRangeOverrideSq;

bool EquipWeaponModel(unsigned char slot, CAppearance *app, AnimBaseWield *wield, unsigned id);

bool BuildAppearanceModel(CAppearance *appearance, AnimBase *entity, bool mode, unsigned id);

typedef EC::Cutscene::Actor::ClipRecord ClipRecord;

// Actor::~Actor calls std::vector<ClipRecord>::~vector (0x007D55B0), while
// ECDynArray<ClipRecord>::Clear expands it. Limit the inline depth only here.
#pragma inline_depth(0)
template <> inline ECBase::ECDynArray<ClipRecord>::~ECDynArray()
{
}

#pragma inline_depth()

template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);

typedef std::vector<float *> NoiseVector;
template __declspec(noinline) void NoiseVector::resize(size_type);
template __declspec(noinline) void CurveVector::resize(size_type);
template __declspec(noinline) bool std::vector<float>::empty() const;

namespace
{
static inline float RoundFloat(volatile float x)
{
    return x;
}

static inline float MaxHeight(float a, float b)
{
    if (b > a)
        return b;
    return a;
}

static inline void RaycastDown(Physics::IPhysicsScene *scene, ECBase::ECDynArray<Math::CollisionOutputParameter> *hits,
                               const Math::Vector4f *from, const Math::Vector4f &dir, unsigned int mask, int zero)
{
    scene->RaycastAllRay(hits, &from->x, &dir.x, mask, zero);
}

static inline unsigned char GetFlagByte(const Math::CollisionOutputParameter *hit)
{
    unsigned int mask = static_cast<unsigned int>(hit->collisionMask);
    return static_cast<unsigned char>(mask >> 24);
}

static inline const unsigned int &CrustAt(const ECBase::ECDynArray<unsigned int> &values, unsigned int i)
{
    unsigned int *p = values.RawFirst();
    if (p)
    {
        unsigned int count = (unsigned int)(values.RawLast() - p);
        p += i;
        if (i < count)
            return *p;
    }
    // DetachCrust takes signed IDs. The fallback here is the signed array's slot at 0x00C2A8D4.
    return reinterpret_cast<const unsigned int &>(ECBase::ECDynArray<int>::s_default);
}

static inline int GetActorIdOf(const EC::Cutscene::Actor *a)
{
    return a->actorId;
}

static inline unsigned PartyLeaderId()
{
    CCParty *party = g_clientExoApp->GetParty();
    return party->leader.Get();
}

} // namespace

static inline void ClearCutsceneSubtitle(GameModeController *controller, LocString &line)
{
    if (controller->GetGameMode() == 5)
    {
        GameModeCutscene *cutscene = static_cast<GameModeCutscene *>(controller->modes[5]);
        cutscene->ClearSubtitle(*line.GetText());
    }
}

// The sound calls take a pointer to a string the caller built.
static inline const ECBase::ECString *StringArgument(const ECBase::ECString &value)
{
    return &value;
}

static inline unsigned char ReadByteById(Gff4::StructReader *r, unsigned id, unsigned char value)
{
    return r->ReadByte(FindField(*r, id), &value);
}

static inline unsigned int ReadDwordById(Gff4::StructReader *r, unsigned id, unsigned value)
{
    return r->ReadDword(FindField(*r, id), &value);
}

static inline void AddOffset(Math::Vector4f *dst, __m128 deltaVal)
{
    dst->v = _mm_add_ps(deltaVal, dst->v);
}

static inline void Sample(Math::Vector4f &delta, float *const &yaw, float *const &pitch, float *const &roll, int idx)
{
    delta.x = yaw[idx];
    delta.y = pitch[idx];
    delta.z = roll[idx];
}

namespace Gff4
{
static inline unsigned char ByteById(StructReader &reader, unsigned id, unsigned char &value)
{
    return reader.ReadByte(FindField(reader, id), &value);
}

static inline float FloatById(StructReader &reader, unsigned id, float value)
{
    return reader.ReadFloat(FindField(reader, id), &value);
}

static inline StructReader StructById(StructReader &reader, unsigned id)
{
    return reader.GetStructField(FindField(reader, id));
}

} // namespace Gff4

bool __cdecl SetModelGoreThreshold(AnimBase *model, float goreLevel);

static inline int ListOffset(const Gff4::StructReader &reader, const Gff4::Field &field)
{
    int offset;
    memcpy(&offset, reader.dataPtr + field.offset, sizeof(offset));
    return offset;
}

static inline void ReadStageList(Gff4::ListReader &list, Gff4::StructReader &reader, Gff4::TemplateView &view,
                                 unsigned id)
{
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(id);
    int offset;
    if (!field || (offset = ListOffset(reader, *field)) == -1)
    {
        list.listAddress = 0;
        list.image = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    else
    {
        unsigned type = static_cast<unsigned short>(field->typeWord);
        Gff4::FileHeader *image = reader.image;
        list.base = image->Data() + offset;
        list.image = image;
        list.imageSize = reader.imageSize;
        list.elementType = type;
    }
}

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(ECBase::ECString *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);

}

} // namespace EC

inline double TimeValue(const volatile float &x)
{
    double t = x;
    return t;
}

static inline void AddClip(ECBase::ECDynArray<ClipRecord> &clips, const ClipRecord &record)
{
    if (clips.IndexOf(record) == -1)
        clips.push_back(record);
}

static inline const wchar_t *ReadSpeakLineName(Gff4::StructReader *reader, unsigned id, const wchar_t *&fallback,
                                               Gff4::TemplateView &view)
{
    fallback = L"";
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadStringPtr(field, &fallback);
}

static inline Math::Vector4f operator+(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f r;
    r.v = _mm_add_ps(a.v, b.v);
    return r;
}

static inline Math::Vector4f operator-(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f r;
    r.v = _mm_sub_ps(a.v, b.v);
    return r;
}

static inline void Place(EC::Cutscene::Actor *a, const Math::Vector4f &v, int flag)
{
    a->SetStagePlace(&v, flag);
}

using ECBase::ECString;

using Gff4::StructReader;

static inline Gff4::Field *FieldById(StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static inline const wchar_t *ReadText(StructReader *reader, unsigned id, const wchar_t *fallback)
{
    return reader->ReadStringPtr(FieldById(reader, id), &fallback);
}

static inline bool ReadFlag(StructReader *reader, unsigned id, unsigned char value, unsigned char &fallback)
{
    fallback = value;
    return reader->ReadByte(FieldById(reader, id), &fallback) != 0;
}

static inline float ReadReal(StructReader *reader, unsigned id, float fallback)
{
    return reader->ReadFloat(FieldById(reader, id), &fallback);
}

// VC8 keeps the image in eax for the curve list when its data base has a name.
// The actor list at the preceding call computes the address in one expression.
template <bool SplitAdd> static inline Gff4::ListReader ReadList(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset;
        memcpy(&offset, reader->dataPtr + fieldOffset, sizeof(offset));
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::FileHeader *image = reader->image;
            unsigned size = reader->imageSize;
            if (SplitAdd)
            {
                char *base = image->Data();
                return Gff4::ListReader(base + offset, image, size, type);
            }
            return Gff4::ListReader(image->Data() + offset, image, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static inline Gff4::ListPtr ReadActionList(StructReader *reader, unsigned id)
{
    Gff4::ListPtr result;
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset;
        memcpy(&offset, reader->dataPtr + fieldOffset, sizeof(offset));
        if (offset != -1)
        {
            Gff4::FileHeader *image = reader->image;
            result.imageSize = reader->imageSize;
            result.list = Gff4::StructReader::ListPointer::HeaderAt(image->Data(), offset);
            result.image = image;
            return result;
        }
    }
    result.list = 0;
    result.image = 0;
    result.imageSize = 0;
    return result;
}

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;
typedef WStringMap<FollowerEntry> FollowerMap;

template <> FollowerMap::WStringMap(FollowerEntry value);
template <> FollowerMap::~WStringMap();

// FUNCTION: 0x00AD3290 `dynamic initializer for 's_followerAniHackEntries''
// FUNCTION: 0x00AD87D0 `dynamic atexit destructor for 's_followerAniHackEntries''
FollowerMap s_followerAniHackEntries((FollowerEntry()));

// FUNCTION: 0x00AD32C0 `dynamic initializer for 'FixedArray<ECBase::ECString>::s_default''
// FUNCTION: 0x00AD87B0 `dynamic atexit destructor for 'FixedArray<ECBase::ECString>::s_default''
__declspec(selectany) ECBase::ECString FixedArray<ECBase::ECString>::s_default;

typedef EC::Cutscene::Actor::ActionFrameBufferEffect::Key FrameBufferKey;
typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue FrameBufferParameter;

// FUNCTION: 0x00AD32E0 `dynamic initializer for 'ECBase::ECDynArray<CutscenePlayer::BindRecord>::s_default''
// FUNCTION: 0x00AD87C0 `dynamic atexit destructor for 'ECBase::ECDynArray<CutscenePlayer::BindRecord>::s_default''
template <>
CutscenePlayer::BindRecord ECBase::ECDynArray<CutscenePlayer::BindRecord>::s_default = CutscenePlayer::BindRecord();

// FUNCTION: 0x00AD3300 `dynamic initializer for 'ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::Key>::s_default''
template <> FrameBufferKey ECBase::ECDynArray<FrameBufferKey>::s_default = FrameBufferKey();

// FUNCTION: 0x00AD3320 `dynamic initializer for 'ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::s_default''
template <> FrameBufferParameter ECBase::ECDynArray<FrameBufferParameter>::s_default = FrameBufferParameter();

// FUNCTION: 0x00AD3350 `dynamic initializer for 'ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default''
// FUNCTION: 0x00AD87A0 `dynamic atexit destructor for 'ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default''

// From src/Conversation/0x007CCD70_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CCD70
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ECBase::ECString &n, const ECBase::ECString &clipName, float start,
                                            float stop, ActionPlayAnimation *action)
    : name(n), desc(clipName)
{
    f38 = start;
    this->action = action;
    f3c = stop;
}

// FUNCTION: 0x007CCDF0
float __cdecl Bezier::SolveParameter(const float points[4][2], float t)
{
    float hi = 1.0f;
    float lo = 0.0f;
    unsigned char iterations = 0;
    float mid;
    while (iterations < 20)
    {
        ++iterations;
        mid = (hi - lo) * 0.5 + lo;
        float err = CubicCoordinate(points, 0, mid) - t;
        if ((float)fabs((double)err) <= kBezierSolveEpsilon)
        {
            break;
        }
        if (err > 0.0f)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    return mid;
}

// FUNCTION: 0x007CCEF0
float __cdecl Bezier::ValueAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return CubicCoordinate(points, 1, s);
}

// FUNCTION: 0x007CCF90
float __cdecl Bezier::DerivativeAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return ((3.0 - s * 12.0) + s * 9.0 * s) * points[1][1] + points[0][1] * ((s * 6.0 - 3.0 * s * s) - 3.0) +
           points[2][1] * (s * 6.0 - s * 9.0 * s) + points[3][1] * (3.0 * s * s);
}

// Original-exe bug: the value != 0 branch writes `flags &= 1` (clearing bits 1..7 and keeping bit 0,
// which is never set) instead of `flags |= 1`, even though AreResourcesLoaded tests `flags & 1` for
// blocking Resources::WaitLoaded and MakeLineCutscene calls SetBlockingLoad(1).
// FUNCTION: 0x007CD010
void CutscenePlayer::SetBlockingLoad(unsigned char value)
{
    if (value != 0)
    {
        flags &= 1;
        return;
    }
    flags &= 0xfe;
}

// FUNCTION: 0x007CD030
void CutscenePlayer::SetStageAtCurrentLocation(bool value)
{
    stageAtCurrentLocation = value;
}

// FUNCTION: 0x007CD040
void CutscenePlayer::SetStageSpeaker(unsigned int speakerId)
{
    stageSpeakerId = speakerId;
}

// FUNCTION: 0x007CD050
void CutscenePlayer::SetView(const Math::Vector4f *position, const Quaternion *orientation, float fov)
{
    viewPosition.v = position->v;
    viewOrientation = *orientation;
    viewFov = fov;
}

// FUNCTION: 0x007CD0A0
unsigned int CutscenePlayer::ResolveTag(ECBase::ECString *tag, int n)
{
    unsigned char resolved = 0;
    return Conversation::ResolveObjectTag(tag, ownerId, 0, n, &resolved);
}

// FUNCTION: 0x007CD0D0
bool CutscenePlayer::Start()
{
    flags = flags | 2;
    bool r = (state == 2);
    playedThrough = false;
    return r;
}

// FUNCTION: 0x007CD0F0
void CutscenePlayer::Skip()
{
    float c = clock;
    flags &= 0xfd;
    state = 7;
    if (c >= runTime)
    {
        playedThrough = true;
    }
}

// FUNCTION: 0x007CD120
Conversation::Participant *CutscenePlayer::FindConversationParticipant(unsigned int id)
{
    if (conversation != 0)
    {
        return conversation->FindParticipant(id);
    }
    return 0;
}

// FUNCTION: 0x007CD140
void EC::Cutscene::Actor::SetMappedObject(unsigned int objectId)
{
    mappedCreatureId = objectId;
    modelNotOwned = true;
}

// From src/Conversation/0x007CD160_EC_Cutscene_Actor_ForceModelLevel.cpp
// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase *modelHolder)
{
    if (modelHolder != 0)
    {
        ProfileLoadTag(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        ProfileLoadTag(9);
    }
}

// FUNCTION: 0x007CD1C0
void EC::Cutscene::Actor::ClearUnmaskedSlots(CAppearance *appearance)
{
    CAppearance *a = appearance;
    if ((inventoryMask & 1) == 0)
        a->ClearInventorySlot(0, 0);
    if ((inventoryMask & 2) == 0)
    {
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

// FUNCTION: 0x007CD250
Conversation::Participant *EC::Cutscene::Actor::FindConversationParticipant()
{
    return player->FindConversationParticipant(mappedCreatureId);
}

// FUNCTION: 0x007CD270
ECBase::ECDynArray<GraphicsStructures::ILight *> *EC::Cutscene::Actor::GetModelComponents()
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *r = 0;
    if (model)
    {
        r = model->slot45();
    }
    return r;
}

// FUNCTION: 0x007CD290
bool CutscenePlayer::IsFinished()
{
    if (state == 6)
    {
        return true;
    }
    if (playUntilVoCompletes)
    {
        return ended && speakingLines == 0;
    }
    return ended;
}

// From src/Conversation/0x007CD2D0_EC_Cutscene_Actor_ActionSound_Stop.cpp
// FUNCTION: 0x007CD2D0
void EC::Cutscene::Actor::ActionSound::Stop()
{
    if (event != 0)
    {
        event->Stop(1);
        playing = 0;
    }
}

// From src/Conversation/0x007CD2F0_EC_Cutscene_Actor_ActionSound_SetPaused.cpp
// FUNCTION: 0x007CD2F0
void EC::Cutscene::Actor::ActionSound::SetPaused(bool paused)
{
    if (event != 0)
    {
        if (paused)
        {
            event->Pause();
            return;
        }
        event->Resume();
    }
}

// From
// src/Conversation/0x007CD310_EC_Cutscene_Actor_ActionHeadtracking_WantsSubsteps.cpp
// FUNCTION: 0x007CD310
bool EC::Cutscene::Actor::ActionHeadtracking::WantsSubsteps()
{
    CutscenePlayer *player = actor->player;
    return !player->seekMode || player->periodicRealignment;
}

// From
// src/Conversation/0x007CD340_EC_Cutscene_Actor_ActionHeadtracking_Reset.cpp
// FUNCTION: 0x007CD340
void EC::Cutscene::Actor::ActionHeadtracking::Reset()
{
    lookAtTime = 0.0f;
}

// FUNCTION: 0x007CD350
void EC::Cutscene::Actor::ActionPlayAnimation::Reset()
{
    extendedGadApplied = false;
}

// From
// src/Conversation/0x007CD360_EC_Cutscene_Actor_ActionPlayAnimation_ResetAppliedGad.cpp
// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    Math::Vector4f zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad.v = zero.v;
    const Quaternion *u = Quaternion::UnitW();
    appliedGadRotation.x = u->x;
    appliedGadRotation.y = u->y;
    appliedGadRotation.z = u->z;
    appliedGadRotation.w = u->w;
}

// From
// src/Conversation/0x007CD3C0_EC_Cutscene_Actor_ActionJumpToPlace_OnBind.cpp
// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f)
    {
        this->Update(0.0f, 0.0f);
    }
}

// From src/Conversation/0x007CD3F0_EC_Cutscene_Actor_ActionSetFog_Reset.cpp
// FUNCTION: 0x007CD3F0
void EC::Cutscene::Actor::ActionSetFog::Reset()
{
    Graphics::SetFogOverride(0);
}

// FUNCTION: 0x007CD400
void SoundEmitter::SetFromRotation(const Quaternion *quat)
{
    __declspec(align(16)) Vector3 up(0.0f, 1.0f, 0.0f);
    Math::Vector4f r;
    Quaternion::RotateVector(&r, quat, &up);
    if (Vector3::NotEquals(&direction, &r))
    {
        direction.v = r.v;
        dirty = 1;
    }
}

// FUNCTION: 0x007CD460 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Rrotate

// FUNCTION: 0x007CD4C0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Min

// FUNCTION: 0x007CD4E0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Rrotate

// FUNCTION: 0x007CD540 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Max

// FUNCTION: 0x007CD560 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Min

// FUNCTION: 0x007CD580 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::const_iterator::_Dec

// FUNCTION: 0x007CD610 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::const_iterator::_Inc

// FUNCTION: 0x007CD680 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Max

// FUNCTION: 0x007CD6A0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::const_iterator::_Dec

// FUNCTION: 0x007CD730 std::vector<CutscenePlayer::BindRecord>::size

// FUNCTION: 0x007CD750
FixedArray<ECBase::ECString>::FixedArray(unsigned int count)
{
    items = 0;
    this->count = count;
    if (count > 0)
        items = new ECBase::ECString[count];
}

// From src/Conversation/0x007CD7F0_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CD7F0
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ClipRecord &src) : name(src.name), desc(src.desc)
{
    f38 = src.f38;
    f3c = src.f3c;
    action = src.action;
}

// FUNCTION: 0x007CD860
double __cdecl GetDoubleAtOffset(char *base, int offset)
{
    return *(double *)(base + offset);
}

// FUNCTION: 0x007CD870 std::_Allocate<CutscenePlayer::BindRecord>

// FUNCTION: 0x007CD8D0 std::_Allocate<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>

// FUNCTION: 0x007CD930 std::_Find<EC::Cutscene::Actor::ClipRecord *,EC::Cutscene::Actor::ClipRecord>

// FUNCTION: 0x007CD9A0 std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*,std::forward_iterator_tag>

// FUNCTION: 0x007CD9F0 std::_Copy_opt<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*,std::forward_iterator_tag>

// FUNCTION: 0x007CDA70 std::_Copy_backward_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*,std::forward_iterator_tag>

// FUNCTION: 0x007CDAC0 std::_Copy_backward_opt<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*,std::forward_iterator_tag>

// FUNCTION: 0x007CDB40 std::_Push_heap<float*,int,float,std::less<float> >

// FUNCTION: 0x007CDBA0 std::_Rotate<float*,int,float>

// FUNCTION: 0x007CDC40
void CutscenePlayer::SetStage(const Math::Vector4f *position, const Quaternion *orientation)
{
    if (stageResRef.size() != 0)
    {
        stagePosition.v = position->v;
        stageOrientation = *orientation;
    }
}

// FUNCTION: 0x007CDC90
void CutscenePlayer::GetCameraView(Math::Vector4f *outPosition, Quaternion *outOrientation, float *outFov)
{
    outPosition->v = viewPosition.v;
    *outOrientation = viewOrientation;
    Graphics::ICamera *cfg = g_graphics->GetCurrentScene()->GetCamera();
    double fov = viewFov;
    *outFov = fov / cfg->GetAspectRatio();
}

// FUNCTION: 0x007CDD10
CCCreature *EC::Cutscene::Actor::GetMappedCreature()
{
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        return g_clientExoApp->GetCreatureById(mappedCreatureId);
    }
    return 0;
}

// FUNCTION: 0x007CDD30
Math::Vector4f EC::Cutscene::Actor::GetPosition()
{
    Math::Vector4f out;
    if (mappedCreatureId != 0xffffffff)
    {
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                Math::Vector4f local;
                float *r = &creature->GetAnimation()->GetPosition(&local)->x;
                _mm_store_ps(&out.x, _mm_load_ps(r));
                return out;
            }
        }
        return out;
    }
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (model != 0)
    {
        Math::Vector4f v;
        out.v = v.FromHomogeneous(&model->GetPlace())->v;
        return out;
    }
    if (assembledEntity != 0)
    {
        Math::Vector4f v;
        float *r = &assembledEntity->GetPosition(&v)->x;
        _mm_store_ps(&out.x, _mm_load_ps(r));
    }
    return out;
}

// FUNCTION: 0x007CDDE0
void EC::Cutscene::Actor::SetOrientation(const Quaternion &quaternion, bool storeAlso)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature)
            {
                creature->GetAnimation()->SetOrientation(&quaternion);
            }
        }
    }
    else
    {
        if (model != 0)
        {
            model->SetOrientation(&quaternion);
        }
        else
        {
            AnimBase *anim = assembledEntity;
            if (anim)
                anim->SetOrientation(&quaternion);
        }
    }
    soundEmitter.SetFromRotation(&quaternion);
    if (storeAlso)
    {
        baseOrientation = quaternion;
    }
    orientation = quaternion;
}

// FUNCTION: 0x007CDEA0
Quaternion *EC::Cutscene::Actor::GetOrientation(Quaternion *outQuaternion)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                creature->GetAnimation()->GetOrientation(outQuaternion);
                return outQuaternion;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            outQuaternion->Quaternion::Quaternion(model->GetOrientation());
            return outQuaternion;
        }
        if (assembledEntity != 0)
        {
            assembledEntity->GetOrientation(outQuaternion);
            return outQuaternion;
        }
    }
    outQuaternion->x = 0.0f;
    outQuaternion->y = 0.0f;
    outQuaternion->z = 0.0f;
    outQuaternion->w = 1.0f;
    return outQuaternion;
}

// FUNCTION: 0x007CDF30
void EC::Cutscene::Actor::AddAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName, float time)
{
    if (!clipName->empty())
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mapped = GetMappedCreature();
                if (mapped != 0)
                {
                    static_cast<SEffectsHolder *>(mapped)->GetAnimation()->SetCurrentAnimationByName(
                        clipName, 0.0f, -1.0f, time, treeName, false);
                }
            }
        }
        else
        {
            if (model != 0)
            {
                ECBase::ECString treeBaseName(*treeName);
                if (treeBaseName.EndsWithNoCase(L".anb", 4))
                    treeBaseName.resize(treeBaseName.size() - 4);
                Graphics::IAnimatable *node = model->AsAnimatable();
                node->PlayAnimationNode(&treeBaseName, clipName, 0.0f, time);
            }
            else
            {
                if (assembledEntity != 0)
                    assembledEntity->PlayAnimationByName(clipName, treeName, 0.0f, time, 1.0f, -1.0f);
            }
        }
    }
}

// FUNCTION: 0x007CE0D0
void EC::Cutscene::Actor::SetAnimationWeight(ECBase::ECString *treeName, ECBase::ECString *clipName, float weight)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mc = GetMappedCreature();
                if (mc != 0)
                {
                    AnimBase *p = static_cast<SEffectsHolder *>(mc)->GetAnimation();
                    p->SetWeight(clipName, weight, -1.0f, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SetAnimationNodeWeight(treeName, *clipName, weight, -1.0f);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetWeight(clipName, weight, -1.0f, treeName);
            return;
        }
    }
}

// FUNCTION: 0x007CE1B0
void EC::Cutscene::Actor::SetAnimationTime(ECBase::ECString *treeName, ECBase::ECString *clipName, float clipTime)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *c = GetMappedCreature();
                if (c != 0)
                {
                    AnimBase *p = c->GetAnimation();
                    p->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
                    return;
                }
            }
        }
        else
        {
            if (model != 0)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SeekAnimationNode(treeName, clipName, clipTime, player->animSoundEvents);
                return;
            }
            if (assembledEntity != 0)
            {
                assembledEntity->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
            }
        }
    }
}

// FUNCTION: 0x007CE290
void EC::Cutscene::Actor::RemoveAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *creature = GetMappedCreature();
                if (creature != 0)
                {
                    AnimBase *sub = static_cast<SEffectsHolder *>(creature)->GetAnimation();
                    sub->StopAnimation(*clipName, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *obj = model->AsAnimatable();
                obj->StopAnimationNode(treeName, *clipName);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->StopAnimation(*clipName, treeName);
        }
    }
}

// FUNCTION: 0x007CE330
void EC::Cutscene::Actor::PlayOrUpdateAnimation(bool *playing, ECBase::ECString *treeName, ECBase::ECString *clipName,
                                                float clipTime, float weight)
{
    if (*playing != false)
    {
        SetAnimationWeight(treeName, clipName, weight);
        SetAnimationTime(treeName, clipName, clipTime);
        return;
    }
    AddAnimation(treeName, clipName, clipTime);
    SetAnimationWeight(treeName, clipName, weight);
    *playing = true;
}

// FUNCTION: 0x007CE3A0
FacialAnimation::FacialAnimationPlayer *EC::Cutscene::Actor::GetFacialAnimationPlayer()
{
    Graphics::IBaseObject *currentModel;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp == 0)
        {
            return 0;
        }
        CCCreature *mapped = GetMappedCreature();
        if (mapped == 0)
        {
            return 0;
        }
        AnimBase *animation = mapped->GetAnimation();
        currentModel = animation->modelLods->currentModel;
    }
    else
    {
        if (model != 0)
        {
            currentModel = model;
        }
        else
        {
            if (assembledEntity == 0)
            {
                return 0;
            }
            currentModel = assembledEntity->modelLods->currentModel;
        }
    }
    if (currentModel != 0)
    {
        FacialAnimation::IFaceAnimatable *face = currentModel->AsFaceAnimatable();
        if (face != 0)
        {
            return face->GetFacialAnimationPlayer();
        }
    }
    return 0;
}

// FUNCTION: 0x007CE410
void EC::Cutscene::Actor::ResetModel()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                creature->GetAnimation()->SetModelVisibleFlag();
                return;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            model->SetFlagBits(0x20);
            model->SetTransformsDirty(true);
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetModelVisibleFlag();
            return;
        }
    }
}

// FUNCTION: 0x007CE490
void EC::Cutscene::Actor::UpdatePoseTransition()
{
    transitionClip.Assign(L"");
    Conversation::Participant *p = FindConversationParticipant();
    if (p != 0)
    {
        if (p->poseId != -1)
        {
            previousPose = p->poseId;
        }
        p->poseId = pose;
        poseTimeIn = p->poseTime;
        p->ambientAnimPattern = ambientAnimPattern;
    }
    if (!followerRuleApplied)
    {
        transitionLength = 0.0f;
        int previousPoseId = previousPose;
        if (previousPoseId == -1)
        {
            transitionDelay = 0.0f;
        }
        if (pose == previousPoseId || previousPoseId == -1)
        {
            transitionDelay = 0.0f;
        }
        else
        {
            ECBase::ECString::Format(&previousPoseClip, L"pose_%d", previousPoseId);
            ECBase::ECString::Format(&transitionClip, L"transition_%d_%d", previousPose, pose);
            if (p != 0)
            {
                p->poseTime = 0.0f;
                return;
            }
        }
    }
}

// FUNCTION: 0x007CE560
void EC::Cutscene::Actor::DispatchMappedCreatureAnimationSounds()
{
    if (mappedCreatureId != 0xffffffff && player->animSoundEvents && g_clientExoApp != 0)
    {
        CCCreature *obj = GetMappedCreature();
        if (obj != 0)
        {
            obj->DispatchAnimationEvents(true);
        }
    }
}

// FUNCTION: 0x007CE5A0
CAppearance *EC::Cutscene::Actor::GetAppearanceRecord()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                return creature->appearance;
            }
        }
    }
    else if (assembledEntity != 0)
    {
        return &appearance;
    }
    return 0;
}

// FUNCTION: 0x007CE5E0
float EC::Cutscene::Actor::GetHeight()
{
    CAppearance *rec = GetAppearanceRecord();
    if (rec != 0)
    {
        return rec->height;
    }
    return 1.75f;
}

// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *c = GetMappedCreature();
            if (c != 0)
            {
                c->GetAnimation()->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0)
    {
        model->AsAnimatable()->ResetHeadBaseNodeToRest();
        return;
    }
    if (assembledEntity != 0)
    {
        assembledEntity->ForwardAnimatable9C();
    }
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

// FUNCTION: 0x007CE6F0
void EC::Cutscene::Actor::ActionSetFog::Update(float dt, float tLocal)
{
    Graphics::FogOverride local;
    local.cap = this->cap;
    _mm_store_ps(&local.red, fog.value);
    local.intensity = this->intensity;
    local.zenith = this->zenith;
    Graphics::SetFogOverride(this->enabled ? &local : 0);
}

// From src/Conversation/0x007CE740_EC_Cutscene_Actor_ActionPlayMovie_Update.cpp
// FUNCTION: 0x007CE740
void EC::Cutscene::Actor::ActionPlayMovie::Update(float dt, float tLocal)
{
    if (actor->player->state != 5)
    {
        if (movieStarted == 0)
        {
            if (tLocal < 0.001 && tLocal - dt <= 0.0)
            {
                Graphics::IMoviePlayer *m = g_graphics->GetMoviePlayer();
                m->Play(path, false);
                SoundManager::Get()->PlayOneShot(StringArgument(L"audio_categories/ducking/OnMovie"), 0, false, 0);
                movieStarted = 1;
            }
            Graphics::IMoviePlayer *m2 = g_graphics->GetMoviePlayer();
            m2->SetElapsedTime(tLocal);
        }
        else
        {
            dt = stop - start;
            if (tLocal >= dt)
            {
                Stop();
                return;
            }
            Graphics::IMoviePlayer *m3 = g_graphics->GetMoviePlayer();
            m3->SetElapsedTime(tLocal);
        }
    }
}

// From src/Conversation/0x007CE880_EC_Cutscene_Actor_ActionPlayMovie_Stop.cpp
// FUNCTION: 0x007CE880
void EC::Cutscene::Actor::ActionPlayMovie::Stop()
{
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = g_graphics->GetMoviePlayer();
        m->Stop();
        SoundManager::Get()->StopByPath(StringArgument(L"audio_categories/ducking/OnMovie"));
        movieStarted = 0;
    }
}

// From src/Conversation/0x007CE920_EC_Cutscene_Actor_ActionPlayMovie_Reset.cpp
// FUNCTION: 0x007CE920
void EC::Cutscene::Actor::ActionPlayMovie::Reset()
{
    if (actor->player->state != 5)
    {
        Stop();
        Graphics::IMoviePlayer *m = g_graphics->GetMoviePlayer();
        m->ClearPreloaded();
    }
}

// From src/Conversation/0x007CE960_EC_Cutscene_Actor_ActionAnimateFace_Stop.cpp
// FUNCTION: 0x007CE960
void EC::Cutscene::Actor::ActionAnimateFace::Stop()
{
    EC::Cutscene::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(1, 1);
    }
    pendingStart = 0;
}

// From
// src/Conversation/0x007CE990_EC_Cutscene_Actor_ActionAnimateFace_SetPaused.cpp
// FUNCTION: 0x007CE990
void EC::Cutscene::Actor::ActionAnimateFace::SetPaused(bool paused)
{
    actor->GetFacialAnimationPlayer();
}

// FUNCTION: 0x007CE9A0
void EC::Cutscene::Actor::ActionAnimateFace::Update(float dt, float tLocal)
{
    if (!(tLocal < 0.001) || !((tLocal - dt) <= 0.0) || actor->player->seekMode != 0)
    {
        EC::Cutscene::CutscenePlayer *player = actor->player;
        if (player->state == 5 && player->seekMode != 0 && wsA.size() != 0 && wsB.size() != 0)
        {
            FacialAnimation::FacialAnimationManager *manager = FacialAnimation::FacialAnimationManager::Get();
            ECBase::ECString *animationSet = &wsA;
            if (manager->LoadAnimSet(animationSet))
            {
                EC::Cutscene::FacialAnimationPlayer *facePlayer = actor->GetFacialAnimationPlayer();
                if (facePlayer != 0)
                {
                    facePlayer->SeekAnimation(animationSet, &wsB, tLocal, headMove);
                }
            }
        }
    }
    else if (!pendingStart && wsA.size() != 0 && wsB.size() != 0)
    {
        FacialAnimation::FacialAnimationManager *manager = FacialAnimation::FacialAnimationManager::Get();
        ECBase::ECString *animationSet = &wsA;
        if (manager->LoadAnimSet(animationSet))
        {
            EC::Cutscene::FacialAnimationPlayer *facePlayer = actor->GetFacialAnimationPlayer();
            if (facePlayer != 0 && facePlayer->PlayAnimation(&wsA, &wsB, 0, headMove, false))
            {
                pendingStart = 1;
            }
        }
    }
    if (pendingStart == 0)
        return;
    EC::Cutscene::FacialAnimationPlayer *facePlayer = actor->GetFacialAnimationPlayer();
    if (facePlayer != 0 && facePlayer->IsPlaying())
    {
        pendingStart = 0;
    }
}

// FUNCTION: 0x007CEAE0 std::_Vector_const_iterator<GraphicsStructures::ObjectNodeCrust*>::operator*

// FUNCTION: 0x007CEB10 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::const_iterator::_Inc

// FUNCTION: 0x007CEB80 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Lrotate

// FUNCTION: 0x007CEBD0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Lrotate

// FUNCTION: 0x007CEC20 std::_Tree_nod<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Node::_Node

// From src/Resources/0x007CEC90_Gff4_StructReader_ReadDouble.cpp
// FUNCTION: 0x007CEC90
double Gff4::StructReader::ReadDouble(Gff4::Field *field, double *default_)
{
    if (field != 0)
    {
        Gff4::ImageView view;
        Gff4::FileHeader *header = GetQword_0x0(&view)->data;
        char *base = header->Data();
        return GetDoubleAtOffset(base, field->offset + (dataPtr - base));
    }
    return *default_;
}

// FUNCTION: 0x007CECE0
void FixedArray<ECBase::ECString>::Clear()
{
    if (items)
    {
        delete[] items;
    }
    items = 0;
    this->count = 0;
}

// FUNCTION: 0x007CED20
void FixedArray<ECBase::ECString>::Resize(unsigned int count)
{
    if (count > 0)
    {
        ECBase::ECString *newItems = new ECBase::ECString[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            newItems[i] = items[i];
        }
        if (items)
        {
            delete[] items;
        }
        this->count = count;
        items = newItems;
    }
    else
    {
        Clear();
    }
}

// FUNCTION: 0x007CEE30 ECBase::ECDynArray<EC::Cutscene::Actor::Action*>::At

// FUNCTION: 0x007CEE60 FixedArray<double>::Resize

// FUNCTION: 0x007CEF80 std::list<EC::Cutscene::Actor*>::_Const_iterator<1>::operator!=

// FUNCTION: 0x007CEFB0
FixedArray<ECBase::ECString>::~FixedArray()
{
    Clear();
}

// FUNCTION: 0x007CEFC0 std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>

// FUNCTION: 0x007CF020 std::_Fill<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord>

// FUNCTION: 0x007CF070 std::_Fill<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord>

// FUNCTION: 0x007CF0D0 std::_Copy_backward_opt<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*>

// FUNCTION: 0x007CF130 std::_Copy_backward_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>

// FUNCTION: 0x007CF190 std::_Copy_backward_opt<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>

// FUNCTION: 0x007CF1F0 std::_Med3<float*,std::less<float> >

// FUNCTION: 0x007CF260 std::_Adjust_heap<float*,int,float,std::less<float> >

// From src/Conversation/0x007CF2D0_EC_Cutscene_Curve_GetVertexCount.cpp
// FUNCTION: 0x007CF2D0
int EC::Cutscene::Curve::GetVertexCount()
{
    if (vertices.elements != 0)
    {
        return *vertices.elements;
    }
    return 0;
}

// FUNCTION: 0x007CF2E0
bool CutscenePlayer::SeekToNextSkipMarker()
{
    for (unsigned i = 0; i < skipMarkers.size(); ++i)
    {
        if (skipMarkers[i] > accumulator)
        {
            jumpTarget = skipMarkers[i];
            return true;
        }
    }
    if (SoundManager::Get()->music)
        SoundManager::Get()->music->ReturnToMainIfFlagged();
    return false;
}

// FUNCTION: 0x007CF390
void CutscenePlayer::BindObject(CCObject *object)
{
    Conversation *c = conversation;
    if (c != 0)
    {
        unsigned int objectId = object->CGameObject_data.Get();
        c->BindParticipant(objectId);
        return;
    }
    Conversation::BindObjectForScene(object);
}

// FUNCTION: 0x007CF3D0
void CutscenePlayer::UnbindObject(CCObject *obj)
{
    Conversation *conv = conversation;
    if (conv != 0)
    {
        unsigned int objectId = obj->CGameObject_data.Get();
        conv->MarkParticipantForRemoval(objectId);
        return;
    }
    Conversation::ReleaseObjectFromScene(obj);
}

// FUNCTION: 0x007D0640
Graphics::IBaseObject *EC::Cutscene::Actor::GetModelHandle()
{
    AnimBase *entity = GetEntity();
    if (entity != 0)
    {
        return entity->modelLods->currentModel;
    }
    return model;
}

// FUNCTION: 0x007CF410
AnimBase *EC::Cutscene::Actor::GetEntity()
{
    AnimBase *result = 0;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *m = GetMappedCreature();
            if (m != 0)
                result = m->GetAnimation();
        }
    }
    else if (assembledEntity != 0)
    {
        result = assembledEntity;
    }
    return result;
}

// FUNCTION: 0x007CF450
void EC::Cutscene::Actor::SetModelPlace(Math::Vector4f *arg, unsigned char storeBase)
{
    Math::Vector4f v;
    Math::Vector4f *__restrict pos = arg;
    float emitterHeight = 0.0f;
    CClientExoApp *app = g_clientExoApp;
    CutscenePlayer *pl = player;
    CCArea *area = pl ? pl->area : 0;
    bool lightOcclusion = pl->lightOcclusion;
    bool cellChanged = false;
    int cell = -1;
    if (lightOcclusion && app && area)
    {
        Location loc;
        loc.orientation.x = 0.0;
        loc.orientation.y = 0.0;
        loc.orientation.z = 0.0;
        loc.areaId = area->CGameObject_data.Get();
        Pathfinding::World *w = app->pathfindingWorld;
        loc.position.v = pos->v;
        if (w && w->GetCellData(loc, 0, &cell))
        {
            cellChanged = cell != lightSubsetCell;
        }
    }
    if (mappedCreatureId != 0xffffffff)
    {
        if (app)
        {
            CCCreature *c = GetMappedCreature();
            if (c)
            {
                AnimBase *anim = c->GetAnimation();
                anim->SetPosition(pos);
                if (lightOcclusion)
                {
                    c->SetLightSubsetIndex(cell);
                }
                CAppearance *ap = c->appearance;
                emitterHeight = 0.9f;
                if (ap)
                {
                    emitterHeight = ap->height * 0.5;
                }
            }
        }
    }
    else
    {
        if (model != 0)
        {
            model->SetPlaceXYZ(&pos->x);
            if (lightOcclusion && cellChanged)
            {
                model->vfunction12(cell);
                lightSubsetCell = cell;
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetPosition(pos);
            if (lightOcclusion && cellChanged && assembledEntity->SetFlaggedMeshValue(cell))
                lightSubsetCell = cell;
        }
    }
    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z + emitterHeight;
    if (Vector3::NotEquals(&soundEmitter.position, &v))
    {
        soundEmitter.position.v = v.v;
        soundEmitter.dirty = 1;
    }
    if (storeBase != 0)
    {
        basePosition.v = pos->v;
    }
    position.v = pos->v;
}

// FUNCTION: 0x007CF640
Math::Vector4f *EC::Cutscene::Actor::GetStageLocalPosition(Math::Vector4f *out)
{
    const Math::Vector4f *st = &player->stagePosition;
    Quaternion inv;
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(GetPosition().v, st->v);
    Quaternion::RotateVector(out, player->stageOrientation.Conjugate(&inv), &diff);
    return out;
}

// FUNCTION: 0x007CF6B0
void EC::Cutscene::Actor::SetStageLocalOrientation(const Quaternion &orientation, bool storeBase)
{
    Quaternion product;
    SetOrientation(*Quaternion::Multiply(&product, player->stageOrientation, orientation), storeBase);
}

// FUNCTION: 0x007CF6F0
Quaternion EC::Cutscene::Actor::GetStageLocalOrientation()
{
    Quaternion worldOrientation;
    Quaternion out;
    Quaternion inv;
    Quaternion::Multiply(&out, *player->stageOrientation.Conjugate(&inv), *GetOrientation(&worldOrientation));
    return out;
}

// FUNCTION: 0x007CF730
LookAt *EC::Cutscene::Actor::GetLookAt()
{
    if (mappedCreatureId == 0xffffffff && assembledEntity == 0)
    {
        return 0;
    }
    CCCreature *c = GetMappedCreature();
    if (c != 0)
    {
        return c->GetLookAt();
    }
    if (lookAt == 0)
    {
        lookAt = new LookAt(GetEntity());
    }
    return lookAt;
}

// FUNCTION: 0x007CF800
void EC::Cutscene::Actor::SetClothPhysics(bool enable)
{
    AnimBase *entity = GetEntity();
    if (entity)
    {
        entity->ForwardModel134(enable);
        return;
    }
    if (model)
    {
        model->SetClothSimulationEnabled(enable);
    }
}

// FUNCTION: 0x007CF840
void EC::Cutscene::Actor::ActionSpeakLine::Update(float dt, float tLocal)
{
    if (tLocal < 0.001 && tLocal - dt <= 0.0 && !actor->player->seekMode)
    {
        if (!playbackAttempted)
        {
            playbackAttempted = 1;
            if (voiceEvent && actor->player->area)
            {
                Math::Vector4f pos = actor->GetPosition();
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
                        GetEclipseGame() && static_cast<unsigned char>(GetEclipseGame()->IsCapturingMovie())
                            ? 0
                            : voiceEvent;
                    if (p->PlayAnimation(&facialAnimSetName, &facialAnimGroupName, sound, faHeadMove, false))
                        isSpeaking = true;
                }
            }
            if (!isSpeaking)
            {
                if (voiceEvent)
                {
                    voiceEvent->Set3DPosition(&actor->GetPosition());
                    voiceEvent->SetOrientationFromQuat(actor->GetOrientation(&Quaternion()));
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
                if (IsLogSuppressed())
                {
                    const wchar_t *tag;
                    if (!obj)
                        tag = L"";
                    else
                        tag = obj->tagText.c_str();
                    ECLog::Log(EngineServices::GetLog(), L".\\ccutscene.cpp", 0x2555, 0x2b,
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
            p->SeekAnimation(&facialAnimSetName, &facialAnimGroupName, tLocal, faHeadMove);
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
                        static_cast<GameModeDialog *>(controller->modes[4])->InvokeConversationOnNPCLineFinished();
                    }
                }
            }
        }
    }
}

// From
// src/Conversation/0x007CFC90_EC_Cutscene_Actor_ActionTogglePhysics_Update.cpp
// FUNCTION: 0x007CFC90
void EC::Cutscene::Actor::ActionTogglePhysics::Update(float dt, float tLocal)
{
    this->actor->SetClothPhysics(this->clothPhysics);
}

// From src/Conversation/0x007CFCA0_EC_Cutscene_Actor_ActionSetGore_Update.cpp
// FUNCTION: 0x007CFCA0
void EC::Cutscene::Actor::ActionSetGore::Update(float dt, float tLocal)
{
    CCCreature *creature = actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(gore);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    AnimBase *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(entity, gore);
    }
}

// From src/Conversation/0x007CFD00_EC_Cutscene_Actor_ActionSetGore_Reset.cpp
// FUNCTION: 0x007CFD00
void EC::Cutscene::Actor::ActionSetGore::Reset()
{
    CCCreature *creature = actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(0.0f);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    AnimBase *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(entity, 0.0f);
    }
}

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(this->actor->travelSlope);
    this->actor->SetStageLocalOrientation(Quaternion::FromYawPitchRoll(angle, 0.0f, 0.0f), 1);
}

// From
// src/Conversation/0x007CFDB0_EC_Cutscene_Actor_ActionDrawWeapon_AttachSlot.cpp
// FUNCTION: 0x007CFDB0
void EC::Cutscene::Actor::ActionDrawWeapon::AttachSlot(unsigned int slot, unsigned int columnHash)
{
    int nodeId;
    AnimBaseWield *w = 0;
    AnimBase *inptr = actor->GetEntity();
    if (inptr != 0 && (inptr->flags & 2) != 0)
    {
        w = dynamic_cast<AnimBaseWield *>(inptr);
        if (w != 0)
        {
            CAppearance *app = actor->GetAppearanceRecord();
            if (app != 0)
            {
                unsigned int base = app->GetSlotBaseItem((unsigned char)slot);
                nodeId = -1;
                bool ok = g_rules->GetInt(6, base, columnHash, &nodeId);
                if (ok)
                {
                    unsigned char gender = app->gender;
                    unsigned short appType = app->appearanceType;
                    unsigned int base0 = app->GetSlotBaseItem(0);
                    w->AttachWeaponToNode(slot & 0xff, nodeId, appType, gender, base0, base);
                }
            }
        }
    }
}

// FUNCTION: 0x007CFE70
const wchar_t *Clip::EventKey::GetString()
{
    Gff4::TemplateView view;
    const wchar_t *defaultValue = 0;
    Gff4::Field *field = GetTemplateView(&view)->GetFieldByIndex(3);
    return ReadStringPtr(field, &defaultValue);
}

// FUNCTION: 0x007CFEB0 std::list<std::pair<ECBase::ECString const,Multithreading::SynchSafePointer<Animation::AnimationTree> > >::_Buynode

// FUNCTION: 0x007CFED0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Buynode

// FUNCTION: 0x007CFF10 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Buynode

// FUNCTION: 0x007CFF50 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Buynode

// FUNCTION: 0x007CFFF0 stdext::unchecked_copy<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>

// FUNCTION: 0x007D0050 std::_Uninit_fill_n<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*,unsigned int,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>

// FUNCTION: 0x007D00A0 std::_Uninit_copy<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*,std::allocator<EC::Cutscene::Actor::ClipRecord> >

// FUNCTION: 0x007D0140 std::_Uninit_copy<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*,std::allocator<EC::Cutscene::Actor::BlendGadRecord> >

// FUNCTION: 0x007D01C0 std::_Median<float*,std::less<float> >

// FUNCTION: 0x007D0270 std::_Make_heap<float*,int,float,std::less<float> >

// From src/Conversation/0x007D02C0_EC_Cutscene_Curve_GetVertexTime.cpp
// FUNCTION: 0x007D02C0
float EC::Cutscene::Curve::GetVertexTime(unsigned int index)
{
    return Gff4::FloatById(vertices.GetStructElement(index), Gff4::FieldId::CutsceneActionCurveVertexTime, 0.0f);
}

// From src/Conversation/0x007D0310_EC_Cutscene_Curve_GetVertexValue.cpp
// FUNCTION: 0x007D0310
float EC::Cutscene::Curve::GetVertexValue(unsigned int index)
{
    return Gff4::FloatById(vertices.GetStructElement(index), Gff4::FieldId::CutsceneActionCurveVertexValue, 0.0f);
}

// FUNCTION: 0x007D0360
EC::Cutscene::Actor *CutscenePlayer::FindActorJumpedToPlaceAt(const ECBase::ECString &tag, float time)
{
    float best = 0.0f;
    EC::Cutscene::Actor *result = 0;
    for (unsigned i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *actor = actors[i];
        if (actor)
        {
            for (unsigned j = 0; j < actor->actions.size(); ++j)
            {
                EC::Cutscene::Actor::Action *action = actor->actions[j];
                if (action->type == 0x19 &&
                    static_cast<EC::Cutscene::Actor::ActionJumpToPlace *>(action)->placeTag == tag &&
                    time >= action->start && action->stop >= best)
                {
                    best = action->stop;
                    result = actor;
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x007D0470
EC::Cutscene::Actor *CutscenePlayer::FindActorById(int id)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->actorId == id)
            return actors[i];
    }
    return 0;
}

// FUNCTION: 0x007D0510
EC::Cutscene::Actor *CutscenePlayer::FindActorByTag(const ECBase::ECString &tag)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->name == tag)
            return actors[i];
    }
    return 0;
}

// FUNCTION: 0x007D05B0
bool CutscenePlayer::IsObjectBound(unsigned int objectId)
{
    unsigned int count = bindRecords.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const BindRecord *record = &bindRecords[i];
        if (record->objectId == objectId)
            return true;
    }
    return false;
}

// FUNCTION: 0x007D10B0
void EC::Cutscene::Actor::ActionPlayAnimation::UndoAppliedGad()
{
    if (appliesGad != 0 && blendsGad == 0 && extendsGadAtEnd == 0)
    {
        {
            Math::Vector4f stagePosition;
            Math::Vector4f adjustedPosition;
            Math::Vector4f *local = actor->GetStageLocalPosition(&stagePosition);
            adjustedPosition.v = _mm_sub_ps(local->v, gad.v);
            actor->SetStagePlace(&adjustedPosition, 0);
        }
        {
            Quaternion inv;
            Quaternion product;
            actor->SetStageLocalOrientation(
                *Quaternion::Multiply(&product, actor->GetStageLocalOrientation(), *appliedGadRotation.Conjugate(&inv)),
                false);
        }
        ResetAppliedGad();
    }
}

// From
// src/Conversation/0x007D1280_EC_Cutscene_Actor_ActionAutoAdjustHeight_Update.cpp
// FUNCTION: 0x007D1280
void EC::Cutscene::Actor::ActionAutoAdjustHeight::Update(float dt, float tLocal)
{
    Math::Vector4f tmp;
    Math::Vector4f *p = this->actor->GetStageLocalPosition(&tmp);
    Math::Vector4f r;
    _mm_store_ps(&r.x, _mm_add_ps(offset.v, p->v));
    this->actor->SetStagePlace(&r, 0);
}

// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Math::Vector4f *localPosition, int flag)
{
    CutscenePlayer *p = player;
    Math::Vector4f tmp;
    Math::Vector4f *r = Quaternion::RotateVector(&tmp, &p->stageOrientation, localPosition);
    Math::Vector4f out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}

// FUNCTION: 0x007D06C0
void EC::Cutscene::Actor::UpdateRoom()
{
    if (player->area == 0)
    {
        return;
    }
    AnimBase *entity = GetEntity();
    Graphics::IBaseObject *mh = GetModelHandle();
    if (entity == 0 && mh == 0)
    {
        return;
    }
    CCArea *area = player->area;
    IRoomLayout *r = area->RoomAt(&GetPosition());
    if (entity != 0)
    {
        entity->ForwardModel37(r);
    }
    else if (mh != 0)
    {
        mh->SetRoom(r);
    }
    if (r != 0)
    {
        room = static_cast<CRoom *>(r)->roomId;
    }
}

// FUNCTION: 0x007D0750
void EC::Cutscene::Actor::ReleaseModelHandle()
{
    if (mappedCreatureId != 0xffffffff || assembledEntity != 0)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
        {
            GraphicsStructures::Object *m = static_cast<GraphicsStructures::Object *>(h);
            if (m != 0)
            {
                ResetModel();
                m->UpdateAnimationNow();
                m->UpdateTransforms(0);
                movedThisStep = false;
            }
        }
    }
}

// FUNCTION: 0x007D07A0
void EC::Cutscene::Actor::GetModelPlacement(Math::Vector4f *position, Quaternion *rotation, Quaternion *third,
                                            bool resetFirst)
{
    if (resetFirst)
    {
        ReleaseModelHandle();
    }
    LookAt *cfg = GetLookAt();
    if (!LookAt::GetModelEyePlacement(cfg, GetModelHandle(), position, rotation, third, 0))
    {
        if (position != 0)
        {
            position->v = GetPosition().v;
        }
        if (rotation != 0)
        {
            __declspec(align(16)) Quaternion tmp;
            *rotation = *GetOrientation(&tmp);
        }
        if (third != 0)
        {
            *third = *Quaternion::UnitW();
        }
    }
}

// FUNCTION: 0x007D0850
void EC::Cutscene::Actor::RealignOrientation(float time)
{
    static float s_toleranceDegrees = 10.0f;
    LookAt *lk = GetLookAt();
    if (lk == 0)
    {
        return;
    }
    bool realignNow = false;
    if (realignForced || (time >= nextRealignTime && player->periodicRealignment))
    {
        realignNow = true;
        nextRealignTime += 1.0;
    }
    if (movedThisStep && !realignNow)
    {
        realignWanted = false;
    }
    Quaternion rot;
    Quaternion offset;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;
    offset.w = 1.0f;
    Quaternion *third = realignWanted ? &offset : 0;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    GetModelPlacement(&pos, &rot, third, realignNow);
    if (third != 0)
    {
        if (!realignSkipsToleranceTest && !realigned)
        {
            float d = Math::VectorUA4f::Dot4(&third->x, &lk->eyeOffsetRotation.x);
            double absd = RoundFloat((float)fabs(d));
            float half = s_toleranceDegrees * 0.017453279346227646 * 0.5;
            float c = (float)cos((double)half);
            if (c < absd)
            {
                third = 0;
            }
        }
    }
    realigned = third != 0;
    lk->SetEyePlacement(&pos, &rot, third);
}

// From src/Conversation/0x007D09C0_EC_Cutscene_Actor_HasHeadtrackingAction.cpp
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid)
    {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i)
        {
            if (actions[i]->type == 0x1c)
                hasHeadtrackingAction = true;
        }
        if (player->state == 3)
            headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}

// From src/Conversation/0x007D0A50_EC_Cutscene_Actor_HasRealignContAt.cpp
// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time)
{
    unsigned int i = 0;
    for (;;)
    {
        if (i >= actions.size())
            return false;
        if (actions[i]->type == 0x1c)
        {
            ActionHeadtracking *action = static_cast<ActionHeadtracking *>(actions[i]);
            if (action->realignCont && action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}

// From src/Conversation/0x007D0B20_EC_Cutscene_Actor_StopActions.cpp
// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0;
    while (i < actions.size())
    {
        actions[i]->Stop();
        ++i;
    }
}

// FUNCTION: 0x007D0B80
void EC::Cutscene::Actor::SetLightRadius(float radius)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c = GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = (*c)[i];
            if (p->GetLightType() == 1)
                static_cast<GraphicsStructures::ObjectNodePointLight &>(*p).SetRadius(radius);
        }
    }
}

// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float *rgba)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c = GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = (*c)[i];
            if (p->GetLightType() == 1)
                static_cast<GraphicsStructures::ObjectNodePointLight &>(*p).SetColor(rgba);
        }
    }
}

// FUNCTION: 0x007D0C80
void EC::Cutscene::Actor::SetLightIntensity(float intensity)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c = GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = (*c)[i];
            if (p->GetLightType() == 1)
                static_cast<GraphicsStructures::ObjectNodePointLight &>(*p).SetIntensity(intensity);
        }
    }
}

// From
// src/Conversation/0x007D0D00_EC_Cutscene_Actor_ActionHeadtracking_Update.cpp
// FUNCTION: 0x007D0D00
void EC::Cutscene::Actor::ActionHeadtracking::Update(float dt, float tLocal)
{
    LookAt *lookAt = actor->GetLookAt();
    if (lookAt == 0)
    {
        return;
    }
    Actor *other = actor->player->FindActorById(targetActorId);
    if (other == actor)
    {
        other = 0;
    }
    bool realign = false;
    if (firstFrame)
    {
        lookAt->Enable();
        lookAt->SetTurnSpeedMultiplier(turnSpeed);
        if (other == 0)
        {
            lookAt->SetNeutralOffset(0.0f, 0.0f);
            lookAt->SetTargetPosition(0, 0);
        }
        if (realignStart)
        {
            actor->realignWanted = 1;
            actor->realignSkipsToleranceTest = 1;
            actor->realignForced = 1;
            actor->RealignOrientation(start + tLocal);
        }
    }
    if (other != 0)
    {
        if (tLocal >= other->nextRealignTime && other->player->periodicRealignment != 0)
        {
            realign = true;
            other->nextRealignTime = other->nextRealignTime + 1.0;
        }
        Math::Vector4f position(0.0f, 0.0f, 0.0f);
        other->GetModelPlacement(&position, 0, 0, realign);
        lookAt->SetTargetPosition(1, &position);
    }
    else
    {
        lookAt->SetTargetPosition(0, 0);
    }
    float step = 1.0f / actor->player->fps;
    double now = tLocal;
    while (step + lookAtTime <= now)
    {
        CutscenePlayer *p = actor->player;
        if (p->seekMode != 0 && p->periodicRealignment == 0)
        {
            step = tLocal - lookAtTime;
        }
        lookAtTime = lookAtTime + step;
        lookAt->Apply(step, false);
        actor->movedThisStep = 1;
    }
}

// FUNCTION: 0x007D0ED0
void EC::Cutscene::Actor::ActionShake::Update(float dt, float tLocal)
{
    float span = stop - start;
    if (tLocal <= span)
    {
        if (shakeType == 1 || shakeType == 2)
        {
            Math::Vector4f delta;
            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
            if (noiseTables.size() >= 3)
            {
                int sampleIndex = static_cast<int>(tLocal / 0.009999999776482582);
                Sample(delta, noiseTables[0], noiseTables[1], noiseTables[2], sampleIndex);
                if (shakeType == 1)
                {
                    Quaternion product;
                    actor->SetStageLocalOrientation(
                        *Quaternion::Multiply(&product, actor->GetStageLocalOrientation(),
                                              Quaternion::FromYawPitchRoll(delta.x, delta.y, delta.z)),
                        0);
                    CutscenePlayer *pl = actor->player;
                    Conversation *conv = pl->conversation;
                    if (conv != 0 && pl->cameraActor == actor)
                    {
                        AddOffset(&conv->cameraTurnOffset, delta.v);
                    }
                }
                else if (shakeType == 2)
                {
                    Math::Vector4f local, moved;
                    moved.v = _mm_add_ps(delta.v, actor->GetStageLocalPosition(&local)->v);
                    actor->SetStagePlace(&moved, 0);
                }
            }
        }
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D1150
void Actor::ActionLinkToActor::Unlink()
{
    Actor *target = actor->player->FindActorById(actorId);
    if (target != 0)
    {
        Graphics::IBaseObject *self = actor->GetModelHandle();
        Graphics::IBaseObject *other = target->GetModelHandle();
        GraphicsStructures::ObjectNode *r = 0;
        if (other != 0 && other->AsAnimatable() != 0)
        {
            if (name.empty())
            {
                r = other->AsAnimatable()->slot26();
            }
            else
            {
                r = other->AsAnimatable()->FindNodeByName(&name);
            }
        }
        if (self != 0 && r != 0)
        {
            self->DetachFromNode(r);
        }
    }
}

} // namespace Cutscene

} // namespace EC

// From
// src/Conversation/0x007D11E0_EC_Cutscene_Actor_ActionMakeActiveCamera_Update.cpp
// FUNCTION: 0x007D11E0
void EC::Cutscene::Actor::ActionMakeActiveCamera::Update(float dt, float tLocal)
{
    if (this->cameraActorId != -1)
    {
        this->actor->player->cameraActor = this->actor->player->FindActorById(this->cameraActorId);
    }
}

// From
// src/Conversation/0x007D1210_EC_Cutscene_Actor_ActionDrawWeapon_Update.cpp
// FUNCTION: 0x007D1210
void EC::Cutscene::Actor::ActionDrawWeapon::Update(float dt, float tLocal)
{
    if (drawMain)
    {
        AttachSlot(3, 0x48859b70);
    }
    else
    {
        AttachSlot(3, 0x7083f7d4);
    }
    if (drawOff)
    {
        AttachSlot(4, 0x9cc4a4af);
    }
    else
    {
        AttachSlot(4, 0xa4c2c80b);
    }
}

// From src/Conversation/0x007D1260_EC_Cutscene_Actor_ActionDrawWeapon_Reset.cpp
// FUNCTION: 0x007D1260
void EC::Cutscene::Actor::ActionDrawWeapon::Reset()
{
    AttachSlot(3, 0x7083f7d4);
    AttachSlot(4, 0xa4c2c80b);
}

// FUNCTION: 0x007D12C0 stdext::_Unchecked_move_backward<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*>

// FUNCTION: 0x007D12F0 stdext::_Unchecked_move_backward<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>

// FUNCTION: 0x007D1320 stdext::_Unchecked_move_backward<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>

// FUNCTION: 0x007D1350 std::_Destroy_range<EC::Cutscene::Actor::ClipRecord,std::allocator<EC::Cutscene::Actor::ClipRecord> >

// FUNCTION: 0x007D13C0 std::_Uninit_fill_n<EC::Cutscene::Actor::BlendGadRecord*,unsigned int,EC::Cutscene::Actor::BlendGadRecord,std::allocator<EC::Cutscene::Actor::BlendGadRecord> >

// FUNCTION: 0x007D1420 std::_Uninit_fill_n<EC::Cutscene::Actor::ClipRecord*,unsigned int,EC::Cutscene::Actor::ClipRecord,std::allocator<EC::Cutscene::Actor::ClipRecord> >

// FUNCTION: 0x007D14C0 std::_Unguarded_partition<float*,std::less<float> >

// FUNCTION: 0x007D1820 std::_Insertion_sort<float*,std::less<float> >

// From src/Conversation/0x007D18A0_Stage_GetPlaceCount.cpp
// FUNCTION: 0x007D18A0
unsigned int Stage::GetPlaceCount()
{
    Gff4::StructReader root;
    Gff4::TemplateView view;
    Gff4::ListReader list;
    GetRootStructReader(&root);
    ReadStageList(list, root, view, Gff4::FieldId::StagePlaceList);
    return Gff4::ListCount(list);
}

// From src/Conversation/0x007D1900_Stage_GetPlaceAt.cpp
// FUNCTION: 0x007D1900
Gff4::StructReader Stage::GetPlaceAt(unsigned int index)
{
    Gff4::StructReader root;
    Gff4::TemplateView view;
    Gff4::ListReader list;
    GetRootStructReader(&root);
    ReadStageList(list, root, view, Gff4::FieldId::StagePlaceList);
    return list.GetStructElement(index);
}

// From src/Conversation/0x007D19A0_Stage_FindPlaceByTag.cpp
// FUNCTION: 0x007D19A0
void Stage::FindPlaceByTag(Gff4::StructReader *out, const wchar_t *tag)
{
    Gff4::ListReader list;
    Gff4::TemplateView view;
    {
        Gff4::StructReader root;
        GetRootStructReader(&root);
        ReadStageList(list, root, view, Gff4::FieldId::StagePlaceList);
    }
    unsigned int count = Gff4::ListCount(list);

    unsigned int i = 0;
    if (count > 0)
    {
        const wchar_t *def = L"";
        do
        {
            Gff4::StructReader reader = list.GetStructElement(i);
            Gff4::Field *f1 = reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::Tag);
            const wchar_t *pa = reader.ReadStringPtr(f1, &def);
            if (wcscmp(pa, tag) == 0)
            {
                *out = reader;
                return;
            }
            i = i + 1;
        } while (i < count);
    }
    Gff4::StructReader *result = out;
    result->image = 0;
    result->imageSize = 0;
    result->dataPtr = 0;
}

// From src/Conversation/0x007D1AF0_Stage_GetCameraCount.cpp
// FUNCTION: 0x007D1AF0
unsigned int Stage::GetCameraCount()
{
    Gff4::StructReader root;
    Gff4::TemplateView view;
    Gff4::ListReader list;
    GetRootStructReader(&root);
    ReadStageList(list, root, view, Gff4::FieldId::StageCameraList);
    return Gff4::ListCount(list);
}

// From src/Conversation/0x007D1B50_Stage_GetCameraAt.cpp
// FUNCTION: 0x007D1B50
Gff4::StructReader Stage::GetCameraAt(unsigned int index)
{
    Gff4::StructReader root;
    Gff4::TemplateView view;
    Gff4::ListReader list;
    GetRootStructReader(&root);
    ReadStageList(list, root, view, Gff4::FieldId::StageCameraList);
    return list.GetStructElement(index);
}

// From src/Conversation/0x007D1BF0_Stage_FindCameraByTag.cpp
// FUNCTION: 0x007D1BF0
void Stage::FindCameraByTag(Gff4::StructReader *out, const wchar_t *tag)
{
    Gff4::ListReader list;
    Gff4::TemplateView view;
    unsigned int count;
    unsigned int idx;
    {
        Gff4::StructReader root;
        GetRootStructReader(&root);
        ReadStageList(list, root, view, Gff4::FieldId::StageCameraList);
    }
    count = Gff4::ListCount(list);
    idx = 0;
    if (idx < count)
    {
        const wchar_t *def = L"";
        do
        {
            Gff4::StructReader reader = list.GetStructElement(idx);
            Gff4::Field *fld = reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::Tag);
            const wchar_t *a = reader.ReadStringPtr(fld, &def);
            int r = wcscmp(a, tag);
            if (r == 0)
            {
                *out = reader;
                return;
            }
            ++idx;
        } while (idx < count);
    }
    out->image = 0;
    out->imageSize = 0;
    out->dataPtr = 0;
}

// From src/Conversation/0x007D1D40_Stage_GetPlacePose.cpp
// FUNCTION: 0x007D1D40
char Stage::GetPlacePose(ECBase::ECString *tag, Math::Vector4f *position, Quaternion *orientation)
{
    Gff4::StructReader local;
    Math::Vector4f def;
    Math::Vector4f outv;
    FindPlaceByTag(&local, tag->c_str());
    if (local.dataPtr != 0)
    {
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        {
            Gff4::TemplateView tmp;
            local.ReadFloatVector3(&outv, local.GetTemplateView(&tmp)->FindFieldById(Gff4::FieldId::Position), &def.x);
        }
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 1.0f;
        position->v = outv.v;
        Math::Vector4f rotation;
        Math::Vector4f *p = local.ReadFloatVector4ById(&rotation, Gff4::FieldId::Orientation, &def);
        orientation->x = p->x;
        orientation->y = p->y;
        orientation->z = p->z;
        orientation->w = p->w;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007D1E10
ECBase::ECString Stage::GetPlaceDefaultCamera(const ECBase::ECString &placeTag)
{
    Gff4::StructReader local;
    Gff4::TemplateView tmp;
    FindPlaceByTag(&local, placeTag.c_str());
    if (local.dataPtr != 0)
    {
        const wchar_t *def = L"";
        Gff4::Field *field = local.GetTemplateView(&tmp)->FindFieldById(Gff4::FieldId::StagePlaceDefaultCamera);
        const wchar_t *s = local.ReadStringPtr(field, &def);
        return ECBase::ECString(s);
    }
    return ECBase::ECString(L"");
}

// FUNCTION: 0x007D1EA0
bool Stage::GetCameraPose(const ECBase::ECString &tag, Math::Vector4f &position, Quaternion &orientation, float &fov,
                          ECBase::ECString &firstTag, ECBase::ECString &secondTag,
                          ECBase::ECDynArray<ECBase::ECString> &lookList, unsigned &lookType)
{
    Gff4::StructReader camera;
    FindCameraByTag(&camera, tag.c_str());
    if (camera.dataPtr)
    {
        Math::Vector4f fallback;
        {
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            Math::Vector4f value;
            camera.ReadFloatVector3(&value, camera.GetTemplateView().FindFieldById(Gff4::FieldId::Position),
                                    &fallback.x);
            position.v = value.v;
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            fallback.w = 1.0f;
            // A 4-aligned slot (Math::Vector4f would be 16-aligned and move the frame).
            Quaternion ori;
            Math::Vector4f *result = camera.ReadFloatVector4ById(&ori, Gff4::FieldId::Orientation, &fallback);
            orientation.x = result->x;
            orientation.y = result->y;
            orientation.z = result->z;
            orientation.w = result->w;
        }
        fov = ReadReal(&camera, Gff4::FieldId::StageCameraFOV, 0.0f);
        unsigned char defaultType = 0;
        lookType = camera.ReadByte(FieldById(&camera, Gff4::FieldId::StageCameraLookingAtType), &defaultType);
        firstTag = camera.ReadWStringById(Gff4::FieldId::StageCameraLookingFrom, ECBase::ECString());
        secondTag = camera.ReadWStringById(Gff4::FieldId::StageCameraLookingAtPrimary, ECBase::ECString());
        ECBase::ECString names =
            camera.ReadWStringById(Gff4::FieldId::StageCameraLookingAtSecondary, ECBase::ECString());
        names.Split(L" ", &lookList);
        return true;
    }
    return false;
}

// Initialize the position components without changing the homogeneous
// component.
inline float InitializePosition(Math::Vector4f &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
    return 0;
}

static inline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.image = 0;
    actions.imageSize = 0;
}

// FUNCTION: 0x007D2CA0
bool CutscenePlayer::GetStageBounds(Vector3f *outMin, Vector3f *outMax)
{
    if (stage.IsValid())
    {
        return stage.GetBounds(&stagePosition, &stageOrientation, outMin, outMax);
    }
    return false;
}

static inline void ReadStagePosition(Gff4::StructReader *reader, Math::Vector4f &position,
                                     const Math::Vector4f &fallback)
{
    Gff4::TemplateView view;
    reader->ReadFloatVector3(&position, reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::Position),
                             &fallback.x);
}

// FUNCTION: 0x007D2170
bool Stage::GetBounds(const Math::Vector4f *stagePosition, const Quaternion *stageOrientation, Vector3f *outMin,
                      Vector3f *outMax)
{
    unsigned placeCount = GetPlaceCount();
    unsigned cameraCount = GetCameraCount();
    if (placeCount + cameraCount < 1)
        return 0;

    outMin->x = 65505.0f;
    outMin->y = 65505.0f;
    outMin->z = 65505.0f;
    outMax->x = -65505.0f;
    outMax->y = -65505.0f;
    outMax->z = -65505.0f;

    unsigned i = 0;
    if (placeCount > 0)
    {
        do
        {
            Math::Vector4f def(0.0f, 0.0f, 0.0f);
            Math::Vector4f vec;
            Math::Vector4f rot;
            ReadStagePosition(&GetPlaceAt(i), vec, def);
            Math::Vector4f *r = Quaternion::RotateVector(&rot, stageOrientation, &vec);
            __m128 v = _mm_add_ps(_mm_load_ps(&r->x), stagePosition->v);
            outMin->simd = _mm_min_ps(outMin->simd, v);
            outMax->simd = _mm_max_ps(outMax->simd, v);
            ++i;
        } while (i < placeCount);
    }

    i = 0;
    if (cameraCount > 0)
    {
        do
        {
            Math::Vector4f def(0.0f, 0.0f, 0.0f);
            Math::Vector4f vec;
            Math::Vector4f rot;
            ReadStagePosition(&GetCameraAt(i), vec, def);
            Math::Vector4f *r = Quaternion::RotateVector(&rot, stageOrientation, &vec);
            __m128 v = _mm_add_ps(stagePosition->v, r->v);
            outMin->simd = _mm_min_ps(outMin->simd, v);
            outMax->simd = _mm_max_ps(outMax->simd, v);
            ++i;
        } while (i < cameraCount);
    }

    outMin->x = outMin->x - 1.0f;
    outMin->y = outMin->y - 1.0f;
    outMin->z = outMin->z - 1.0f;
    outMax->x = outMax->x + 1.0f;
    outMax->y = outMax->y + 1.0f;
    outMax->z = outMax->z + 1.0f;
    return 1;
}

// From src/Conversation/0x00A3C530_CutsceneShake_MakeNoise.cpp
void CutsceneShake_FillRandom(float *, int);

void CutsceneShake_GaussianSmooth(int, int, float *, float *);

void CutsceneShake_MakeOctaveNoise(unsigned int, float, bool, float, int, float, float *, int);

// From src/Conversation/0x007D2350_EC_Cutscene_Curve_Curve.cpp
// FUNCTION: 0x007D2350
EC::Cutscene::Curve::Curve(Gff4::StructReader *gff4Struct)
{
    Gff4::StructReader *reader = gff4Struct;
    float def = 0.0f;
    Gff4::TemplateView view;
    {
        Gff4::TemplateView baseView;
        Gff4::Field *field =
            reader->GetTemplateView(&baseView)->FindFieldById(Gff4::FieldId::CutsceneActionCurveBaseValue);
        baseValue = reader->ReadFloat(field, &def);
    }
    {
        Gff4::ListReader list;
        reader->ReadList(&list,
                         reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionCurveVertices));
        vertices = list;
        reader->ReadList(&list,
                         reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionCurveTransitions));
        overrideValue = 0.0f;
        hasValueOverride = 0;
        transitions = list;
    }
}

// From src/Conversation/0x007D2440_EC_Cutscene_Curve_ValueAt.cpp
// FUNCTION: 0x007D2440
float EC::Cutscene::Curve::ValueAt(float time)
{
    if (hasValueOverride != 0)
    {
        return overrideValue;
    }
    if ((vertices.elements != 0 ? *vertices.elements : 0) == 0)
    {
        return baseValue;
    }
    {
        if (time <= GetVertexTime(0))
        {
            return GetVertexValue(0);
        }
        int count = (vertices.elements != 0) ? *vertices.elements : 0;
        if (time >= GetVertexTime(count - 1))
        {
            int last = (vertices.elements != 0) ? *vertices.elements : 0;
            return GetVertexValue(last - 1);
        }
        int index = 0;
        for (int i = 1; i < GetVertexCount(); ++i)
        {
            float vt = GetVertexTime(i);
            if (time - 0.0001 < vt && vt < time + 0.0001)
                return GetVertexValue(i);
            if (time < vt)
            {
                index = i - 1;
                break;
            }
        }
        unsigned char defaultKind = 0;
        switch (Gff4::ByteById(transitions.GetStructElement(index), Gff4::FieldId::CutsceneActionCurveTransType,
                               defaultKind))
        {
        case 0: {
            Gff4::StructReader firstControl =
                transitions.GetStructElement(index).ReadStructById(Gff4::FieldId::CutsceneActionCurveTransControl1);
            Gff4::StructReader secondControl =
                transitions.GetStructElement(index).ReadStructById(Gff4::FieldId::CutsceneActionCurveTransControl2);
            float points[4][2];
            points[0][0] = GetVertexTime(index);
            points[0][1] = GetVertexValue(index);
            {
                float fallback = 0.0f;
                points[1][0] = firstControl.ReadFloatById(Gff4::FieldId::CutsceneActionCurveVertexTime, &fallback);
            }
            {
                float fallback = 0.0f;
                points[1][1] = firstControl.ReadFloatById(Gff4::FieldId::CutsceneActionCurveVertexValue, &fallback);
            }
            {
                float fallback = 0.0f;
                points[2][0] = secondControl.ReadFloatById(Gff4::FieldId::CutsceneActionCurveVertexTime, &fallback);
            }
            {
                float fallback = 0.0f;
                points[2][1] = secondControl.ReadFloatById(Gff4::FieldId::CutsceneActionCurveVertexValue, &fallback);
            }
            points[3][0] = GetVertexTime(index + 1);
            points[3][1] = GetVertexValue(index + 1);
            return Bezier::ValueAt(points, time);
        }
        case 1: {
            float t0 = GetVertexTime(index);
            float v0 = GetVertexValue(index);
            float t1 = GetVertexTime(index + 1);
            float v1 = GetVertexValue(index + 1);
            double delta = static_cast<double>(v1) - v0;
            float fraction = (time - t0) / (t1 - t0);
            return static_cast<float>(v0 + fraction * delta);
        }
        case 2: {
            return GetVertexValue(index);
        }
        }
    }
    return baseValue;
}

// From src/Conversation/0x007D2760_EC_Cutscene_Curve_SlopeAt.cpp
// FUNCTION: 0x007D2760
float EC::Cutscene::Curve::SlopeAt(float t)
{
    int count = (vertices.elements != 0) ? *vertices.elements : 0;
    if (count <= 1)
        return 0.0f;
    {
        if (t <= GetVertexTime(0))
        {
            t = GetVertexTime(0);
        }
        else if (t >= GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1))
        {
            t = GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1);
        }
        unsigned int index = 0;
        for (int i = 1; i < GetVertexCount(); ++i)
        {
            if (GetVertexTime(i) >= t)
            {
                index = i - 1;
                break;
            }
        }
        unsigned int next = index + 1;
        double d = GetVertexTime(next);
        float seg = d - GetVertexTime(index);
        if (seg <= Math::EPSILON)
            return 0.0f;
        {
            unsigned char kindDefault = 0;
            switch (Gff4::ByteById(transitions.GetStructElement(index), Gff4::FieldId::CutsceneActionCurveTransType,
                                   kindDefault))
            {
            case 0: {
                Gff4::StructReader a = Gff4::StructById(transitions.GetStructElement(index),
                                                        Gff4::FieldId::CutsceneActionCurveTransControl1);
                Gff4::StructReader b = Gff4::StructById(transitions.GetStructElement(index),
                                                        Gff4::FieldId::CutsceneActionCurveTransControl2);
                float points[4][2];
                points[0][0] = GetVertexTime(index);
                points[0][1] = GetVertexValue(index);
                points[1][0] = Gff4::FloatById(a, Gff4::FieldId::CutsceneActionCurveVertexTime, 0.0f);
                points[1][1] = Gff4::FloatById(a, Gff4::FieldId::CutsceneActionCurveVertexValue, 0.0f);
                points[2][0] = Gff4::FloatById(b, Gff4::FieldId::CutsceneActionCurveVertexTime, 0.0f);
                points[2][1] = Gff4::FloatById(b, Gff4::FieldId::CutsceneActionCurveVertexValue, 0.0f);
                points[3][0] = GetVertexTime(next);
                points[3][1] = GetVertexValue(next);
                return Bezier::DerivativeAt(points, t) / seg;
            }
            case 1: {
                float v1 = GetVertexValue(index);
                float v2 = GetVertexValue(next);
                return (v2 - v1) / seg;
            }
            default:
                return 0.0f;
            }
        }
    }
    return 0.0f;
}

namespace
{
struct StageFacingBuf
{
    Math::Vector4f up;
    float pad0, pad1, pad2;
    float angle;
    Math::Vector4f direction;
};
} // namespace

// FUNCTION: 0x007D2AA0
bool CutscenePlayer::SetStageByTag(const ECBase::ECString &tag)
{
    if (g_clientExoApp != 0 && !stageResRef.empty() && tag.size() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        unsigned int leaderId = party->leader.Get();
        CCCreature *__restrict creature = g_clientExoApp->GetCreatureById(leaderId);
        CCArea *area = creature->Area();
        StageFacingBuf facing;
        Math::Vector4f &up = facing.up;
        Math::Vector4f &dir = facing.direction;
        Math::Vector4f position;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        if (stageAtCurrentLocation)
        {
            CCCreature *spk = g_clientExoApp->GetCreatureById(stageSpeakerId);
            if (spk == 0)
                return false;
            position.v = spk->position.v;
            up.v = _mm_sub_ps(creature->position.v, position.v);
            Math::Vector4f normalized;
            dir.v = Vector3::Normalized(&normalized, &up)->v;
        }
        else
        {
            CCArea::StageEntry *entry = area->FindNearestNamedEntry(tag, creature->position);
            if (entry->resource.size() == 0)
                return false;

            position.CopyXYZ(&entry->position.x);
            __m128 entryPosition = position.v;
            _ReadWriteBarrier();
            position.v = entryPosition;
            up.CopyXYZ(&entry->direction.x);
            dir.v = up.v;
        }
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        facing.angle = Vector3::ToAngle(dir);
        facing.angle = facing.angle * 0.017453279346227646;
        {
            Quaternion rotation;
            SetStage(&position, rotation.FromAxisAngle(&up.x, facing.angle));
        }
        stageResource = Resources::Find(stageResRef, DAT_00AF046C);
        if (stageResource.resource != 0)
        {
            unsigned int sz = stageResource.Size();
            stage = Stage(stageResource.Data(), sz);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x007D39B0 std::_Sort_heap<float*,std::less<float> >

// FUNCTION: 0x007D3A10
void CutscenePlayer::UpdateLodPositions(float t)
{
    if (area != 0)
    {
        EC::ChunkManager *cm = area->chunkManager_658;
        if (cm != 0)
        {
            Math::Vector4f p;
            SampleLodPosition(&p.x, t);
            cm->streamPoint.v = p.v;
            double time = t + 1.0;
            if (!(runTime > time))
            {
                time = runTime;
            }
            SampleLodPosition(&p.x, (float)time);
            cm->lodPosition.v = p.v;
        }
    }
}

// FUNCTION: 0x007D2CF0
float *CutscenePlayer::SampleLodPosition(float *out, float time)
{
    if (lodCurves.size() != 3)
    {
        out[0] = stagePosition.x;
        out[1] = stagePosition.y;
        out[2] = stagePosition.z;
        return out;
    }
    Math::Vector4f pos;
    EC::Cutscene::Curve *&z = lodCurves[2];
    EC::Cutscene::Curve *&y = lodCurves[1];
    EC::Cutscene::Curve *&x = lodCurves[0];
    float a = x->ValueAt(time);
    float b = y->ValueAt(time);
    float c = z->ValueAt(time);
    pos.x = a;
    pos.y = b;
    pos.z = c;
    Math::Vector4f buf;
    Math::Vector4f *r = Quaternion::RotateVector(&buf, &lodOriginOri, &pos);
    pos.v = _mm_add_ps(lodOriginPos.v, r->v);
    r = Quaternion::RotateVector(&buf, &stageOrientation, &pos);
    _mm_store_ps(out, _mm_add_ps(stagePosition.v, r->v));
    return out;
}

// FUNCTION: 0x007D2E70
char __cdecl EC::Cutscene::ReadAreaTagAndLodPosition(ECBase::ECString *resourceName, ECBase::ECString *outAreaTag,
                                                     Math::Vector4f *outLodPosition)
{
    Resources res = Resources::Find(*resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned int size = res.Size();
        void *data = res.Data();
        Gff4::ImageView view(data, size);
        if (view.IsValid())
        {
            Gff4::StructReader root;
            view.GetRootStructReader(&root);
            const wchar_t *def = L"";
            const wchar_t *s;
            {
                Gff4::TemplateView tv;
                Gff4::Field *field = root.GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::EnvArea);
                s = root.ReadStringPtr(field, &def);
            }
            if (s != 0)
            {
                if (wcslen(s) != 0)
                {
                    outAreaTag->Assign(s);
                    Gff4::ListReader list;
                    root.ReadListById(&list, Gff4::FieldId::CutsceneLodCurves);
                    if (list.elements == 0 || *list.elements != 3)
                    {
                        Math::Vector4f z(0.0f, 0.0f, 0.0f);
                        outLodPosition->v = z.v;
                    }
                    else
                    {
                        Curve x(&list.GetStructElement(0));
                        Curve y(&list.GetStructElement(1));
                        Curve z(&list.GetStructElement(2));
                        outLodPosition->x = x.ValueAt(0.0f);
                        outLodPosition->y = y.ValueAt(0.0f);
                        outLodPosition->z = z.ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// From src/Conversation/0x007D30B0_EC_Cutscene_Actor_Action_EvalCurve.cpp
// FUNCTION: 0x007D30B0
float EC::Cutscene::Actor::Action::EvalCurve(int curveIndex, float tLocal)
{
    Curve *&c = CurveAt(curveIndex);
    float time = start + tLocal;
    return c->ValueAt(time);
}

// From src/Conversation/0x007D3100_EC_Cutscene_Actor_ActionSound_Update.cpp
// FUNCTION: 0x007D3100
void EC::Cutscene::Actor::ActionSound::Update(float dt, float tLocal)
{
    unsigned idx = 0;
    while (true)
    {
        if (idx >= curves.size())
            break;
        if (CurveAt(idx)->HasVertices() && event)
        {
            EclipsePrivate::ParamInfo info;
            float v = EvalCurve(idx, tLocal);
            if (event->GetParameterInfoByIndex(idx, &info))
            {
                float val = (v + 100.0) / 100.0;
                if (val > info.rangeMax)
                    val = info.rangeMax;
                if (val < info.rangeMin)
                    val = info.rangeMin;
                info.value = val;
                event->SetParameterByIndex(idx, &info);
            }
        }
        ++idx;
    }
    if (tLocal < 0.001 && tLocal - dt <= 0.0)
    {
        if (event && !event->IsPlaying(1))
            playing = 0;
    }
    if (event && !event->IsPlaying(1) && !playing)
    {
        CutscenePlayer *player = actor->player;
        if (player->state == 5)
        {
            if (player->clock < stop && !player->seekMode)
            {
                float d = player->clock - start;
                playing = event->Start(0, true);
                float zero = 0.0f;
                if (d > zero)
                    event->SetPlaybackPositionMs((unsigned long long)(__int64)(d * 1000.0));
            }
        }
        else
        {
            playing = event->Start(0, true);
        }
    }
}

namespace
{
struct LinkRotationsBuf
{
    Quaternion rot;
    Quaternion ori;
};
} // namespace

// From
// src/Conversation/0x007D32F0_EC_Cutscene_Actor_ActionMoveSpline_Update.cpp
// FUNCTION: 0x007D32F0
void EC::Cutscene::Actor::ActionMoveSpline::Update(float dt, float tLocal)
{
    Math::Vector4f in;
    Math::Vector4f rot;
    float x = EvalCurve(0, tLocal);
    float y = EvalCurve(1, tLocal);
    float z = EvalCurve(2, tLocal);
    in.x = x;
    in.y = y;
    in.z = z;
    Actor *a = this->actor;
    Math::Vector4f *r = Quaternion::RotateVector(&rot, &a->originOri, &in);
    __m128 s = _mm_load_ps(&r->x);
    s = _mm_add_ps(s, a->originPos.v);
    in.v = s;
    this->actor->SetStagePlace(&in, 1);

    Curve *const &p2 = CurveAt(2);
    Curve *const &p1 = CurveAt(1);
    Curve *const &p0 = CurveAt(0);

    float t0 = TimeValue(tLocal) + start;
    rot.x = p0->SlopeAt(t0);
    float t1 = TimeValue(tLocal) + start;
    rot.y = p1->SlopeAt(t1);
    float t2 = TimeValue(tLocal) + start;
    rot.z = p2->SlopeAt(t2);
    this->actor->travelSlope.v = rot.v;
}

// From src/Conversation/0x007D3460_EC_Cutscene_Actor_ActionRotate_Update.cpp
// FUNCTION: 0x007D3460
void EC::Cutscene::Actor::ActionRotate::Update(float dt, float tLocal)
{
    float yaw = EvalCurve(0, tLocal);
    float pitch = EvalCurve(1, tLocal);
    float roll = EvalCurve(2, tLocal);
    Quaternion r;
    actor->SetStageLocalOrientation(
        *Quaternion::Multiply(&r, actor->originOri, Quaternion::FromYawPitchRoll(yaw, pitch, roll)), 1);
}

// From src/Conversation/0x007D3500_EC_Cutscene_Actor_ActionCameraFOV_Update.cpp
// FUNCTION: 0x007D3500
void EC::Cutscene::Actor::ActionCameraFOV::Update(float dt, float tLocal)
{
    this->actor->fov = this->EvalCurve(0, tLocal);
}

// From
// src/Conversation/0x007D3520_EC_Cutscene_Actor_ActionLightRadius_Update.cpp
// FUNCTION: 0x007D3520
void EC::Cutscene::Actor::ActionLightRadius::Update(float dt, float tLocal)
{
    this->actor->SetLightRadius(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007D3550_EC_Cutscene_Actor_ActionLightIntensity_Update.cpp
// FUNCTION: 0x007D3550
void EC::Cutscene::Actor::ActionLightIntensity::Update(float dt, float tLocal)
{
    this->actor->SetLightIntensity(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007D3580_EC_Cutscene_Actor_ActionLightColor_Update.cpp
// FUNCTION: 0x007D3580
void EC::Cutscene::Actor::ActionLightColor::Update(float dt, float tLocal)
{
    float c0 = EvalCurve(0, tLocal);
    float c1 = EvalCurve(1, tLocal);
    float color[4];
    color[0] = c0;
    color[1] = c1;
    color[2] = EvalCurve(2, tLocal);
    color[3] = 1.0f;
    actor->SetLightColor(color);
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D35F0
void Actor::ActionLinkToActor::Reset()
{
    Unlink();
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D3600
Math::Vector4f *EC::Cutscene::Actor::GetStagePlacePosition(Math::Vector4f *out, ECBase::ECString *placeTag)
{
    __declspec(align(16)) Quaternion orientation;
    CutscenePlayer *p = player;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    p->stage.GetPlacePose(placeTag, out, &orientation);
    return out;
}

// FUNCTION: 0x007D3640 std::vector<GraphicsStructures::ObjectNodeCrust*>::begin

// FUNCTION: 0x007D3670 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Lbound

// FUNCTION: 0x007D3730 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Lbound

// FUNCTION: 0x007D37F0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Erase

// FUNCTION: 0x007D3830 ECBase::ECDynArray<float>::VectorContains

// FUNCTION: 0x007D38B0 ECBase::ECDynArray<float>::Back

// FUNCTION: 0x007D3910 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::IndexOf

// FUNCTION: 0x007D3A90
Quaternion *EC::Cutscene::Actor::GetExtendedGadOrientation(Quaternion *out)
{
    *out = *Quaternion::UnitW();
    for (BlendGadRecord *it = extendedList.Begin(); it != extendedList.End(); ++it)
    {
        if (it->flag && it->weight < 0.0f)
        {
            Quaternion product;
            *out = *Quaternion::Multiply(&product, it->orientation, *out);
        }
    }
    return out;
}

// FUNCTION: 0x007D3BC0
void EC::Cutscene::Actor::ResetClipGads()
{
    for (ClipRecord *it = clipRecords.Begin(); it != clipRecords.End(); ++it)
    {
        it->action->ResetAppliedGad();
    }
}

// FUNCTION: 0x007D3C80
void EC::Cutscene::Actor::ActionPlayAnimation::RotateGadDelta(Math::Vector4f *vec)
{
    Actor *a = actor;
    if (a->player->henchmanActor == a)
    {
        Math::Vector4f rotated;
        Math::Vector4f *r = Quaternion::RotateVector(&rotated, &a->GetStageLocalOrientation(), vec);
        vec->v = r->v;
    }
    {
        Math::Vector4f rotated;
        __declspec(align(16)) Quaternion orientation;
        Math::Vector4f *r2 = Quaternion::RotateVector(&rotated, actor->GetExtendedGadOrientation(&orientation), vec);
        vec->v = r2->v;
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D3CF0
void Actor::ActionLinkToActor::Update(float dt, float tLocal)
{
    Actor *target = actor->player->FindActorById(actorId);
    if (target == 0)
        return;
    if (name.empty() && field4C != -1)
    {
        if (flag49)
        {
            Graphics::IBaseObject *m = target->GetModelHandle();
            if (m != 0)
            {
                GraphicsStructures::CrustHookMap *map = m->GetCrustMap();
                if (map != 0)
                {
                    GraphicsStructures::CrustHookMap::NodeList **slot = map->FindSlot(field4C);
                    if (*slot != 0)
                    {
                        const GraphicsStructures::CrustHookMap::NodeList *hooks = *slot;
                        GraphicsStructures::ObjectNode *h = *hooks->begin();
                        name = *h->GetName();
                    }
                }
            }
        }
        else
        {
            C2DASource *t = g_rules->gdaStore->FindTable(0x5b);
            if (t != 0)
                t->GetStringByRowId(field4C, 0x90028895, &name);
        }
    }
    Graphics::IBaseObject *self = actor->GetModelHandle();
    Graphics::IAnimatable *b = 0;
    GraphicsStructures::ObjectNode *c = 0;
    Graphics::IBaseObject *th = target->GetModelHandle();
    if (th != 0 && th->AsAnimatable() != 0)
    {
        b = th->AsAnimatable();
        if (name.empty())
            c = b->slot26();
        else
            c = b->FindNodeByName(&name);
    }
    if (self != 0 && c != 0)
    {
        if (flag48)
        {
            LinkRotationsBuf rotations;
            Quaternion conj;
            Math::VectorUA4f pos;
            {
                Actor *a = actor;
                Math::Vector4f d;
                Math::Vector4f stagePos;
                const __m128 stagePosition = a->GetStageLocalPosition(&stagePos)->v;
                d.v = _mm_sub_ps(stagePosition, a->originPos.v);
                Math::Vector4f *r =
                    Quaternion::RotateVector((Math::Vector4f *)&rotations.rot, actor->originOri.Conjugate(&conj), &d);
                pos.x = r->x;
                pos.y = r->y;
                pos.z = r->z;
                pos.w = 1.0f;
            }
            Quaternion::Multiply(&rotations.ori, *actor->originOri.Conjugate(&conj),
                                 rotations.rot.Quaternion::Quaternion(actor->GetStageLocalOrientation()));
            self->AttachToObjectNode(static_cast<GraphicsStructures::Object *>(b), c, c->GetName(), &pos,
                                     &rotations.ori);
            if (actor->player->state == 5)
            {
                b->UpdateAnimationNow();
                Math::Vector4f p(0, 0, 0, 1);
                Quaternion q(0, 0, 0, 1);
                c->UpdateAndGetWorldTranslation(&p.x);
                c->UpdateAndGetWorldRotation(&q);
                {
                    Math::Vector4f tmp3;
                    actor->SetModelPlace(tmp3.FromHomogeneous(Math::Vector4f::AddHomogeneous(
                                             (Math::Vector4f *)&conj, &p,
                                             (Math::Vector4f *)Quaternion::RotateVector4((Math::Float4 *)&rotations.rot,
                                                                                         &q, (Math::Float4 *)&pos))),
                                         1);
                }
                {
                    Quaternion product;
                    actor->SetOrientation(*Quaternion::Multiply(&product, q, rotations.ori), true);
                }
                actor->hasClipTravelTransform = 1;
                actor->clipTravelPosition.NormalizedW(p);
                actor->clipTravelOrientation = q;
            }
        }
        else
        {
            self->AttachToObjectNode(static_cast<GraphicsStructures::Object *>(b), c, c->GetName(), 0, 0);
        }
        if (tLocal >= stop - start)
            self->DetachFromNode(c);
    }
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D40A0 std::vector<EC::Cutscene::Actor::ClipRecord>::_Destroy

// FUNCTION: 0x007D40C0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Ufill

// FUNCTION: 0x007D4100 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::erase

// FUNCTION: 0x007D4150 std::vector<EC::Cutscene::Actor::ClipRecord>::_Ufill

// FUNCTION: 0x007D4190 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::_Umove<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue*>

// FUNCTION: 0x007D41C0 std::vector<EC::Cutscene::Actor::ClipRecord>::_Umove<EC::Cutscene::Actor::ClipRecord*>

// FUNCTION: 0x007D41F0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Umove<EC::Cutscene::Actor::BlendGadRecord*>

// FUNCTION: 0x007D4220
void EC::Cutscene::Actor::SetVisible(bool visible)
{
    Graphics::IBaseObject *m = GetModelHandle();
    if (m == 0)
        return;
    {
        unsigned i = 0;
        for (; i < player->actors.size(); ++i)
        {
            if (player->actors[i] == 0)
                continue;
            Actor *other = player->actors[i];
            int target = other->crustTarget;
            if (target != -1 && target == actorId)
            {
                unsigned char on = m->GetFlags() & 1;
                bool isOn = (on == 1);
                if (isOn == visible)
                    return;
                if (visible)
                    m->SetFlagBits(1);
                else
                    m->ClearFlagBits(1);
                m->SetTransformsDirty(true);
                return;
            }
        }
        Graphics::ISceneInstance *scene = player->scene;
        if (scene != 0)
        {
            m = GetModelHandle();
            if (m != 0)
            {
                int local = (int)m - 8;
                bool contained = scene->GetObjects()->Contains(&local);
                if (contained == true && visible == true)
                    return;
                _ReadWriteBarrier();
                if (contained == false && visible == false)
                    return;
                {
                    CCCreature *c = GetMappedCreature();
                    AnimBase *e;
                    if (c != 0)
                        e = c->GetAnimation();
                    else
                        e = GetEntity();
                    if (e != 0)
                    {
                        if (visible == true)
                        {
                            e->AddToScene(scene);
                            if (c != 0)
                            {
                                c->SetEffectsActive(true);
                                return;
                            }
                        }
                        else
                        {
                            e->RemoveFromScene();
                            if (c != 0)
                            {
                                c->SetEffectsActive(false);
                                return;
                            }
                        }
                    }
                    else
                    {
                        if (visible == true)
                        {
                            scene->AddObject(m, 1);
                            return;
                        }
                        scene->RemoveObject(m, false);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007D4410
void EC::Cutscene::Actor::DetachCrust(int hostActorId, int crustActorId)
{
    Actor *host = player->FindActorById(hostActorId);
    Actor *crust = player->FindActorById(crustActorId);
    if (host != 0 && crust != 0)
    {
        Graphics::IBaseObject *a = host->GetModelHandle();
        Graphics::IBaseObject *b = crust->GetModelHandle();
        if (a != 0 && b != 0)
        {
            a->DetachEffectObject(b);
            a->UnbindEmittersFromPhysics(b);
            b->ClearFlagBits(1);
            crust->crustApplied = 0;
            crust->crustTarget = -1;
            host->crustActorIds.RemoveValue(crustActorId);
        }
    }
}

// From
// src/Conversation/0x007D44C0_EC_Cutscene_Actor_ActionChangeVisibility_Update.cpp
// FUNCTION: 0x007D44C0
void EC::Cutscene::Actor::ActionChangeVisibility::Update(float dt, float tLocal)
{
    this->actor->SetVisible(this->visible);
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D44D0
void Actor::ActionChangeVisibility::Reset()
{
    CCCreature *creature = this->actor->GetMappedCreature();
    if (creature != 0)
    {
        SEffectsHolder *holder = static_cast<SEffectsHolder *>(creature);
        this->actor->SetVisible(holder->IsActive());
        return;
    }
    this->actor->SetVisible(true);
}

} // namespace Cutscene

} // namespace EC

// From
// src/Conversation/0x007D4500_EC_Cutscene_Actor_ActionFrameBufferEffect_Update.cpp
// FUNCTION: 0x007D4500
void EC::Cutscene::Actor::ActionFrameBufferEffect::Update(float dt, float tLocal)
{
    if (effect == 0)
        return;
    if (!addedToScreenList)
    {
        g_screenFrameBufferEffects.Add(effect, 1);
        addedToScreenList = true;
    }
    effect->SetEnabled(actor->master != 0 || actor->player->cameraActor == actor);

    for (unsigned i = 0; i < keys.size(); ++i)
    {
        float value = keys[i].defaultValue;
        if (keys[i].curve != -1)
        {
            value = EvalCurve(keys[i].curve, tLocal);
        }
        keys[i].resource->SetValue(value);
    }

    for (unsigned j = 0; j < parameters.size(); ++j)
    {
        ParameterValue parameter = parameters[j];
        for (int k = 0; k < 4; k++)
        {
            int curve = parameter.curve[k];
            if (curve != -1)
                parameter.v[curve] = EvalCurve(curve, tLocal);
        }
        Math::VectorUA4f value(parameter.v);
        parameters[j].target->value = value;
    }

    if (timeResource != 0)
    {
        switch (timeResource->kind)
        {
        case 3:
            static_cast<Renderer::FBFloat32Resource *>(timeResource)->SetValue(tLocal);
            break;
        case 5:
            static_cast<Renderer::FBEclipseResource *>(timeResource)->value = tLocal;
            break;
        }
    }
    float duration = stop - start;
    if (tLocal >= duration)
    {
        Renderer::FrameBufferEffect *e = effect;
        g_screenFrameBufferEffects.effects.RemoveValue(e);
        addedToScreenList = false;
    }
}

// From
// src/Conversation/0x007D4800_EC_Cutscene_Actor_ActionFrameBufferEffect_Reset.cpp
// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    Renderer::FrameBufferEffect *entry = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(entry);
    addedToScreenList = false;
}

// FUNCTION: 0x007D4830 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::find

// FUNCTION: 0x007D48B0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::erase

// FUNCTION: 0x007D4B80 std::vector<EC::Cutscene::Actor::ClipRecord>::erase

// FUNCTION: 0x007D4BF0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::erase

// FUNCTION: 0x007D4C40 std::vector<EC::Cutscene::Actor::ClipRecord>::_Insert_n

// FUNCTION: 0x007D4F60 std::list<EC::Cutscene::Actor*>::_Incsize

// FUNCTION: 0x007D5000 std::vector<EC::Cutscene::Actor::ClipRecord>::insert

// FUNCTION: 0x007D50B0 std::_Sort<float*,int,std::less<float> >

// FUNCTION: 0x007D51A0 EC::Cutscene::Actor::FollowerAniHackEntry::~FollowerAniHackEntry

// FUNCTION: 0x007D5220 WStringMap<EC::Cutscene::Actor::FollowerAniHackEntry>::Find

// FUNCTION: 0x007D5280 std::pair<ECBase::ECString const,EC::Cutscene::Actor::FollowerAniHackEntry>::~pair

// FUNCTION: 0x007D52E0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::erase

// FUNCTION: 0x007D53B0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::_Insert

// FUNCTION: 0x007D55B0 std::vector<EC::Cutscene::Actor::ClipRecord>::~vector

// FUNCTION: 0x007D55F0 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::RemoveAt

// FUNCTION: 0x007D56B0 std::vector<EC::Cutscene::Actor::ClipRecord>::reserve

// FUNCTION: 0x007D57F0 std::vector<EC::Cutscene::Actor::ClipRecord>::resize

// FUNCTION: 0x007D5910 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::_Insert_n

// FUNCTION: 0x007D5BD0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Insert_n

// FUNCTION: 0x007D5EC0 std::vector<EC::Cutscene::Actor::ClipRecord>::push_back

// FUNCTION: 0x007D5F60 std::list<EC::Cutscene::Actor*>::_Insert<std::list<EC::Cutscene::Actor*>::_Const_iterator<1> >

// FUNCTION: 0x007D6080
void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)
{
    unsigned int i = 0;
    while (i < clipRecords.InlineSize())
    {
        ClipRecord *r = &clipRecords[i];
        double start = r->f38;
        double t = time;
        if (!(t < start || t >= r->f3c))
        {
            ++i;
        }
        else
        {
            RemoveAnimation(&r->name, &r->desc);
            r->action->UndoAppliedGad();
            clipRecords.RemoveAt(i);
        }
    }
}

// FUNCTION: 0x007D6140
void EC::Cutscene::Actor::UpdatePose(float t)
{
    float clipTime;
    if (!usesPose)
        return;
    if (transitionLength == 0.0f && transitionClip.size() && treeName.size())
    {
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            Animation::AnimationManager::Get()->GetTree(player->blendtree);
        if (tree.target)
        {
            int index = tree.Get()->FindEntryIndex(transitionClip.c_str());
            if (index != -1)
            {
                transitionLength =
                    Animation::AnimationManager::Get()->GetAnimationLength(tree.Get()->GetNodeClipName(index));
            }
        }
        if (transitionLength == 0.0f)
            transitionClip.Assign(L"");
    }
    RemoveAnimationsNotCovering(t);
    if (previousPoseClip.size() && t < transitionDelay)
    {
        clipTime = t + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, clipTime, weight);
    }
    else if (t < transitionDelay + transitionLength && transitionClip.size())
    {
        float blend;
        clipTime = t - transitionDelay;
        blend = 1.0f;
        if (clipTime <= 0.5f)
        {
            blend = clipTime * 2.0f;
            float weight = ((1.0f - animationWeightSum) * (1.0f - blend) < 0.0f)
                               ? 0.0f
                               : (1.0f - animationWeightSum) * (1.0f - blend);
            PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, t + poseTimeIn, weight);
        }
        else
        {
            RemoveAnimation(&treeName, &previousPoseClip);
            previousPosePlaying = false;
        }
        float weight = ((1.0f - animationWeightSum) * blend < 0.0f) ? 0.0f : (1.0f - animationWeightSum) * blend;
        PlayOrUpdateAnimation(&transitionPlaying, &treeName, &transitionClip, clipTime, weight);
        realignWanted = true;
    }
    else
    {
        RemoveAnimation(&treeName, &previousPoseClip);
        RemoveAnimation(&treeName, &transitionClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        if (previousPoseClip.size())
            poseTimeIn = 0.0f;
        realignWanted = !posePlaying;
        realignForced = !posePlaying;
        if (!posePlaying && !transitionClip.size() && previousPose != pose && GetLookAt())
        {
            GetLookAt()->ResetToNeutral();
            GetLookAt()->ClearEyeOffsetRotation();
            realignSkipsToleranceTest = true;
        }
        clipTime = (t - transitionLength - transitionDelay) * poseSpeed + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&posePlaying, &treeName, &poseClip, clipTime, weight);
        AnimBase *entity;
        if (followerEntryFound && (entity = GetEntity()) != 0)
        {
            float w = 0.0 > (1 < animationWeightSum ? 1 : animationWeightSum)
                          ? 0.0f
                          : (1 < animationWeightSum ? 1 : animationWeightSum);
            entity->SetRootWeightById(1, 1.0f - w, -1.0f);
            entity->SetWeight(&player->blendtreeName, w, -1.0f, &player->blendtreeName);
        }
        Conversation::Participant *participant = FindConversationParticipant();
        if (participant)
            participant->poseTime = clipTime;
    }
    ResetModel();
}

// FUNCTION: 0x007D6630 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::insert

// FUNCTION: 0x007D67E0 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ReserveIfAboveSize

// FUNCTION: 0x007D6820 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::resize

// FUNCTION: 0x007D6960 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::insert

// FUNCTION: 0x007D6A10 std::vector<EC::Cutscene::Actor::BlendGadRecord>::resize

// FUNCTION: 0x007D6AF0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::insert

// FUNCTION: 0x007D6BA0 std::list<EC::Cutscene::Actor*>::_Assign<std::list<EC::Cutscene::Actor*>::_Const_iterator<1> >

// FUNCTION: 0x007D6C00 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >::insert

// FUNCTION: 0x007D6E00 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::_Erase

// FUNCTION: 0x007D6E40 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray

// FUNCTION: 0x007D6EB0 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::push_back

// FUNCTION: 0x007D6F50 std::vector<EC::Cutscene::Actor::BlendGadRecord>::push_back

// FUNCTION: 0x007D6FF0 std::list<EC::Cutscene::Actor*>::list

// FUNCTION: 0x007D7080 CutscenePlayer::BindRecord::BindRecord

// From src/Conversation/0x007D7100_CutscenePlayer_BindRecord_operator.cpp
// FUNCTION: 0x007D7100
CutscenePlayer::BindRecord &CutscenePlayer::BindRecord::operator=(const BindRecord &src)
{
    objectId = src.objectId;
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    facing.x = src.facing.x;
    facing.y = src.facing.y;
    facing.z = src.facing.z;
    finalPos.x = src.finalPos.x;
    finalPos.y = src.finalPos.y;
    finalPos.z = src.finalPos.z;
    finalOri.x = src.finalOri.x;
    finalOri.y = src.finalOri.y;
    finalOri.z = src.finalOri.z;
    finalOri.w = src.finalOri.w;
    putBack = src.putBack;
    animationTreeNames = src.animationTreeNames;
    return *this;
}

// From src/Conversation/0x007D7180_EC_Cutscene_Actor_CollectDependencies.cpp
// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(Core::ListQueue<Actor *> &list)
{
    if (cameraTarget != -1)
    {
        Actor *a = player->FindActorById(cameraTarget);
        if (a != 0)
        {
            list.push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        actions[i]->CollectDependencies(list);
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D7210
void Actor::ActionLinkToActor::CollectDependencies(Core::ListQueue<Actor *> &actorList)
{
    Actor *found = actor->player->FindActorById(actorId);
    if (found != 0)
    {
        actorList.push_back(found);
    }
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D7280 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::erase

// FUNCTION: 0x007D7550 std::map<ECBase::ECString,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::operator[]

// From
// src/Conversation/0x007D7640_EC_Cutscene_Actor_FollowerAniHackEntry_FollowerAniHackEntry.cpp
// FUNCTION: 0x007D7640
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry &src)
    : name(src.name), list0(src.list0), list1(src.list1)
{
}

static inline void ScaleConversationTurn(float factor, const Math::Vector4f &turn, Math::Vector4f &offset)
{
    offset.x = factor * turn.x;
    offset.y = factor * turn.y;
    offset.z = factor * turn.z;
}

// FUNCTION: 0x007D76B0 std::list<std::pair<ECBase::ECString const,Multithreading::SynchSafePointer<Animation::AnimationTree> > >::clear

// FUNCTION: 0x007D7740 std::pair<ECBase::ECString const,EC::Cutscene::Actor::FollowerAniHackEntry>::pair

// FUNCTION: 0x007D77A0 ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::ECDynArray

// FUNCTION: 0x007D7820 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::Clear

// FUNCTION: 0x007D7940 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray

// FUNCTION: 0x007D79C0 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear

// FUNCTION: 0x007D7AC0 ECBase::ECDynArray<Resources>::SwapRemoveAt

// FUNCTION: 0x007D7B80 Core::ListQueue<EC::Cutscene::Actor *>::ListQueue(const Core::ListQueue<EC::Cutscene::Actor *> &)

// FUNCTION: 0x007D7BA0 std::_Copy_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*>

// FUNCTION: 0x007D7BF0 std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*>

// FUNCTION: 0x007D7C40 std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord> >

// FUNCTION: 0x007D7CE0
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry() : list0(0), list1(0)
{
}

// FUNCTION: 0x007D7D50
char CutscenePlayer::AreResourcesLoaded()
{
    unsigned int index = 0;
    while (index < preloads.size())
    {
        if (preloads[index].State() != 2)
        {
            if ((flags & 1) == 0)
            {
                return 0;
            }
            if (!Resources::WaitLoaded(&preloads[index]))
            {
                preloads.SwapRemoveAt(index);
                state = 6;
                return 0;
            }
        }
        index = index + 1;
    }
    return 1;
}

// The tag's character at i, or its terminator when the tag is shorter (the same clamp as
// ECString::_Ptr_at_clamped 0x00403E00).
static inline const wchar_t &TagCharAt(const ECBase::ECString &tag, unsigned int i)
{
    return i <= tag.size() ? tag[i] : tag[tag.size()];
}

// FUNCTION: 0x007D7E00
void CutscenePlayer::MoveHenchmanActorsToEnd()
{
    unsigned int count = actors.size();
    unsigned int moved = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->mappingTag.StartsWith(L"HENCHMAN ", 9))
        {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
            ++moved;
        }
    }
    // Order the moved henchmen by the character after "HENCHMAN ".
    unsigned int total = actors.size();
    for (unsigned int i = total - moved; i < total; ++i)
    {
        if (actors[i] != 0)
        {
            for (unsigned int j = i + 1; j < total; ++j)
            {
                if (actors[j] != 0 && TagCharAt(actors[j]->mappingTag, 9) < TagCharAt(actors[i]->mappingTag, 9))
                {
                    EC::Cutscene::Actor *swap = actors[i];
                    actors[i] = actors[j];
                    actors[j] = swap;
                }
            }
        }
    }
}

// FUNCTION: 0x007D80A0
void CutscenePlayer::MoveCrustActorsToEnd()
{
    unsigned int count = actors.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->crustTarget != -1)
        {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
        }
    }
}

// FUNCTION: 0x007D8140
bool CutscenePlayer::LoadSoundProject(const ECBase::ECString &project)
{
    if (SoundManager::Get()->LoadProject(&project, false))
    {
        soundProjects.push_back(project);
        return true;
    }
    return false;
}

// FUNCTION: 0x007D8180
void EC::Cutscene::Actor::AddBlendGad(float weight, float *position, float *orientation)
{
    BlendGadRecord rec;
    rec.weight = weight;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = 0;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    blendList.push_back(rec);
}

// FUNCTION: 0x007D81E0
void EC::Cutscene::Actor::AddExtendedGad(float time, float *position, float *orientation, unsigned char flag)
{
    BlendGadRecord rec;
    rec.weight = time;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = flag;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    extendedList.push_back(rec);
}

// FUNCTION: 0x007D8240
void EC::Cutscene::Actor::ApplyBlendGads()
{
    float sum = 0.0f;
    for (BlendGadRecord *it = blendList.Begin(); it != blendList.End(); ++it)
    {
        sum = it->weight + sum;
    }
    if (1e-06 < sum)
    {
        for (BlendGadRecord *it = blendList.Begin(); it != blendList.End(); ++it)
        {
            float t = it->weight / sum;
            __declspec(align(16)) Vector3 v(it->position[0], it->position[1], it->position[2]);
            Math::Vector4f offset;
            offset.x = v.x * t;
            offset.y = v.y * t;
            offset.z = v.z * t;
            Quaternion q;
            Quaternion::Slerp(&q, Quaternion::UnitW(), &it->orientation, t);
            Math::Vector4f curPos;
            Math::Vector4f place(_mm_add_ps(GetStageLocalPosition(&curPos)->v, offset.v));
            SetStagePlace(&place, 0);
            Quaternion prod;
            SetStageLocalOrientation(*Quaternion::Multiply(&prod, q, GetStageLocalOrientation()), false);
        }
    }
    blendList.Clear(false);
}

// FUNCTION: 0x007D84A0
void EC::Cutscene::Actor::ApplyExtendedGads()
{
    BlendGadRecord *cur = extendedList.Begin();
    for (; cur != extendedList.End(); ++cur)
    {
        if (cur->weight < 0.0f)
        {
            Math::Vector4f offset;
            offset.x = cur->position[0];
            offset.y = cur->position[1];
            offset.z = cur->position[2];
            Math::Vector4f pos;
            Math::Vector4f sum;
            Math::Vector4f *p = GetStageLocalPosition(&pos);
            _mm_store_ps(&sum.x, _mm_add_ps(_mm_load_ps(&p->x), _mm_load_ps(&offset.x)));
            SetStagePlace(&sum, 0);
            Quaternion product;
            SetStageLocalOrientation(*Quaternion::Multiply(&product, cur->orientation, GetStageLocalOrientation()),
                                     false);
        }
        else
        {
            Math::Vector4f pos;
            pos.x = cur->position[0];
            pos.y = cur->position[1];
            pos.z = cur->position[2];
            AddBlendGad(cur->weight, &pos.x, &cur->orientation.x);
        }
    }
}

// FUNCTION: 0x007DD3C0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Buynode

// FUNCTION: 0x007DD460 std::vector<CutscenePlayer::BindRecord>::_Destroy

// FUNCTION: 0x007DD490 stdext::_Unchecked_move_backward<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*>

// FUNCTION: 0x007DD4C0
void CutscenePlayer::Step(float dt, bool playAll)
{
    unsigned int i;

    for (i = 0; i < actors.size(); ++i)
    {
        actors[i]->movedThisStep = false;
        actors[i]->stepStartPosition.v = actors[i]->GetPosition().v;
    }

    ECBase::ECDynArray<float> times(0u);
    CollectStepTimes(dt, times);
    float prev = clock - dt;
    std::vector<float>::iterator it = times.begin();
    while (it != times.end())
    {
        for (i = 0; i < actors.size(); ++i)
        {
            actors[i]->Advance(*it - prev, *it, playAll);
        }
        prev = *it;
        ++it;
    }

    if (cameraActor != 0)
    {
        float fov = cameraActor->fov;
        {
            Quaternion orient;
            SetView(&cameraActor->GetPosition(), cameraActor->GetOrientation(&orient), fov);
        }
        SoundManager::Get()->SetListenerPosition(&cameraActor->GetPosition(), 0);
        {
            Quaternion orient;
            SoundManager::Get()->SetListenerOrientationFromQuat(cameraActor->GetOrientation(&orient));
        }
        if (state == 5)
        {
            SoundManager::Get()->FlushListenerPosition();
            SoundManager::Get()->Update(5, dt);
        }
    }

    i = 0;
    while (i < actors.size())
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a->room == -1)
        {
            a->UpdateRoom();
            ++i;
            continue;
        }
        else
        {
            Math::Vector4f start;
            start.x = a->stepStartPosition.x;
            start.y = a->stepStartPosition.y;
            start.z = a->stepStartPosition.z;
            Math::Vector4f current = actors[i]->GetPosition();
            float dx = start.x - current.x;
            float dy = start.y - current.y;
            float dz = start.z - current.z;
            if (fabs(dx) > 0.001f && fabs(dy) > 0.001f && fabs(dz) > 0.001f)
            {
                a->UpdateRoom();
            }
        }
        ++i;
    }
    UpdateLodPositions(clock);
}

// FUNCTION: 0x007DA1E0
void EC::Cutscene::Actor::Advance(float dt, float t, bool flag)
{
    animationWeightSum = 0.0f;
    hasClipTravelTransform = 0;
    Math::Vector4f zero;
    static_cast<volatile float &>(zero.x) = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    clipTravelPosition.v = zero.v;
    const Quaternion &unit = *Quaternion::UnitW();
    clipTravelOrientation.x = unit.x;
    int curCat = -1;
    clipTravelOrientation.y = unit.y;
    clipTravelOrientation.z = unit.z;
    static_cast<volatile float &>(clipTravelOrientation.w) = unit.w;
    int tgt = static_cast<volatile int &>(crustTarget);
    realignWanted = false;
    realignSkipsToleranceTest = false;
    realignForced = false;
    if (tgt != -1 && !crustApplied)
    {
        Actor *actor = player->FindActorById(tgt);
        if (actor != 0)
        {
            Graphics::IBaseObject *selfH = GetModelHandle();
            Graphics::IBaseObject *actH = actor->GetModelHandle();
            if (selfH != 0 && actH != 0)
            {
                bool r = actH->AttachEffectObject(selfH);
                crustApplied = r;
                if (r)
                {
                    actH->BindEmittersToPhysics(selfH);
                    actor->crustActorIds.push_back(actorId);
                }
            }
        }
    }
    if (crustApplied)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
            h->SetFlagBits(1);
    }
    unsigned idx = 0;
    for (;;)
    {
        if (idx >= actions.size())
        {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action *cur = actions[idx];
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (actions[idx]->start <= t + 0.0001)
        {
            if (actions[idx]->stop >= t - 0.0001)
            {
                if (!flag)
                {
                    // Advance tests the low return byte from virtual slot 0x18.
                    if (actions[idx]->vf18())
                        goto next;
                }
                Action *a = actions[idx];
                float tLocal = t - actions[idx]->start;
                a->Update(dt, tLocal);
                actions[idx]->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}

// FUNCTION: 0x007D8610
void EC::Cutscene::Actor::UpdateBetweenCategories(int fromCategory, int toCategory, float time)
{
    if (fromCategory <= 20 && toCategory > 20)
    {
        UpdatePose(time);
        ApplyExtendedGads();
        ApplyBlendGads();
        ResetClipGads();
        if (GetLookAt())
        {
            if (pose == -1 && previousPose != -1 && time < 0.0001)
            {
                GetLookAt()->ResetToNeutral();
                GetLookAt()->ClearEyeOffsetRotation();
                realignWanted = true;
                realignSkipsToleranceTest = true;
                realignForced = true;
            }
            if (HasHeadtrackingAction())
            {
                if (time < 0.0001 && GetLookAt())
                {
                    realignWanted = true;
                    realignForced = true;
                    if (player->state == 5)
                        realignSkipsToleranceTest = true;
                }
                if (HasRealignContAt(time))
                    realignWanted = true;
                RealignOrientation(time);
            }
        }
    }

    if (fromCategory < 50 && toCategory >= 50)
    {
        if (cameraTarget != -1)
        {
            if (!cameraTargetActor)
                cameraTargetActor = player->FindActorById(cameraTarget);
            if (cameraTargetActor)
            {
                Math::Vector4f direction;
                Math::Vector4f normalized;
                {
                    Math::Vector4f target, position;
                    cameraTargetActor->GetStageLocalPosition(&target);
                    GetStageLocalPosition(&position);
                    _mm_store_ps(&direction.x, _mm_sub_ps(target.v, position.v));
                }

                _mm_store_ps(&direction.x, _mm_load_ps(&Vector3::Normalized(&normalized, &direction)->x));
                float yaw = Vector3::ToAngle(direction);
                float pitch = Vector3::Elevation(&direction);
                float roll = Quaternion::Roll(GetStageLocalOrientation());
                Quaternion result = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
                SetStageLocalOrientation(result, false);
            }
        }

        if (player->cameraActor == this && player->conversation)
        {
            Math::Vector4f offset(0.0f, 0.0f, 0.0f);
            player->conversation->cameraTurnOffset.v = offset.v;
            if (time <= 3.0f)
            {
                ScaleConversationTurn(static_cast<float>(1.0 - time / 3.0), player->conversationTurnOffset, offset);
                Quaternion result;
                SetStageLocalOrientation(
                    *Quaternion::Multiply(&result, GetStageLocalOrientation(),
                                          Quaternion::FromYawPitchRoll(offset.x, offset.y, offset.z)),
                    false);
                player->conversation->cameraTurnOffset.v =
                    _mm_add_ps(player->conversation->cameraTurnOffset.v, offset.v);
            }
        }
    }
}

// From src/Conversation/0x007D8920_EC_Cutscene_Actor_Reset.cpp
// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    nextRealignTime = 0.0f;
    for (unsigned i = 0; i < clipRecords.size(); ++i)
    {
        RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);
    }
    clipRecords.Clear(false);
    if (usesPose)
    {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList.Clear(false);
    extendedList.Clear(false);
    for (unsigned k = 0; k < actions.size(); ++k)
    {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt *lk = GetLookAt();
    Conversation::Participant *p = FindConversationParticipant();
    if (p == 0 && lk != 0)
    {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}

// From src/Conversation/0x007D8B00_EC_Cutscene_Actor_CollectStepTimes.cpp
// FUNCTION: 0x007D8B00
void EC::Cutscene::Actor::CollectStepTimes(float prev, float time, std::vector<float> &outTimes)
{
    ECBase::ECDynArray<float> &times = static_cast<ECBase::ECDynArray<float> &>(outTimes);
    for (unsigned i = 0; i < actions.size(); ++i)
    {
        if (actions[i]->start >= prev && actions[i]->start <= time && (!times.VectorContains(actions[i]->start)))
            outTimes.push_back(actions[i]->start);

        if (actions[i]->stop >= prev && (actions[i]->stop <= time) && !times.VectorContains(actions[i]->stop))
            outTimes.push_back(actions[i]->stop);

        if (usesPose && transitionLength > 0.0f)
        {
            float t = transitionDelay + transitionLength;
            if (t >= prev && t <= time && !times.VectorContains(t))
                outTimes.push_back(t);
        }

        if (player->state == 5 && actions[i]->WantsSubsteps())
        {
            float t = (int)(prev * 30.0 + 0.5) / 30.0f;
            while (t < prev)
                t += 0.033333335071802139;
            while (t < time)
            {
                if (!times.VectorContains(t))
                    outTimes.push_back(t);
                t += 0.033333335071802139;
            }
        }
    }
}

// From src/Conversation/0x007DA1E0_EC_Cutscene_Actor_Advance.cpp
// FUNCTION: 0x007D8EB0
bool EC::Cutscene::Actor::TraceGroundHeight(float *position, float range)
{
    static const float s_noGroundHeight = -100000.0f;
    Physics::IPhysicsScene *scene = player->scene->GetPhysicsScene(0);
    if (scene == 0)
        return false;

    bool found = false;
    float height = s_noGroundHeight;
    Math::Vector4f from;
    from.x = position[0];
    from.y = position[1];
    from.z = range + position[2];

    ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
    RaycastDown(scene, &hits, &from, Math::Vector4f(0.0f, 0.0f, -1.0f), 0x24, 0);

    for (unsigned int i = 0; i < hits.size(); ++i)
    {
        Math::CollisionOutputParameter *e = &hits[i];
        if (!(GetFlagByte(e) & 1))
        {
            found = true;
            e = &hits[i];
            float h = e->pointZ;
            height = MaxHeight(height, h);
        }
    }
    if (found)
        position[2] = height;
    return found;
}

// FUNCTION: 0x007DD050 EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera

// From
// src/Conversation/0x007DD0D0_EC_Cutscene_Actor_ActionAutoAdjustHeight_ActionAutoAdjustHeight.cpp
// FUNCTION: 0x007DD0D0
EC::Cutscene::Actor::ActionAutoAdjustHeight::ActionAutoAdjustHeight(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor), offset(0.0f, 0.0f, 0.0f)
{
    if (g_clientExoApp != 0)
    {
        CCParty *p = g_clientExoApp->GetParty();
        if (p != 0)
        {
            p = g_clientExoApp->GetParty();
            int id = p->leader.Get();
            CCCreature *c = g_clientExoApp->GetCreatureById(id);
            if (c != 0)
            {
                float h = c->GetHeight(false);
                Math::Vector4f tmp;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = h - 1.75;
                offset.v = tmp.v;
            }
        }
    }
}

// From src/Conversation/0x007D9040_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007D9040
EC::Cutscene::Actor::Action::~Action()
{
    curves.DeleteAll(false);
}

// From src/Conversation/0x007DA530_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007DA530 EC::Cutscene::Actor::Action::Action

// From src/Conversation/0x007D90A0_EC_Cutscene_Actor_Action_LoadCurves.cpp
// FUNCTION: 0x007D90A0
void EC::Cutscene::Actor::Action::LoadCurves(Gff4::StructReader *gffStruct)
{
    Gff4::StructReader *reader = gffStruct;
    Gff4::ListReader list;
    Gff4::TemplateView view;
    reader->ReadList(&list, reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionCurves));
    curves.resize(Gff4::ListCount(list));
    for (unsigned int i = 0; i < Gff4::ListCount(list); ++i)
    {
        CurveAt(i) = new Curve(&list.GetStructElement(i));
    }
}

// From
// src/Conversation/0x007D91A0_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007D91A0
EC::Cutscene::Actor::ActionSound::~ActionSound()
{
    if (event != 0)
    {
        SoundEventInstance *local = event;
        Emitter *em = &actor->soundEmitter;
        em->instances.RemoveValue(local);
        if (actor->player->skipped == 0)
        {
            event->PinProject(true);
        }
        else
        {
            if (event == 0)
                goto done;
            delete event;
        }
        event = 0;
    }
done:;
}

// From
// src/Conversation/0x007D9270_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    noiseTables.DeleteAll(false);
}

// FUNCTION: 0x007D92E0
void EC::Cutscene::Actor::ActionPlayAnimation::ApplyGadStep(float tLocal, float weight)
{
    unsigned int positionWords = gadPosition.Count();
    Math::Vector4f vec = AnimClip::SampleVectorKeys(
        Gff4::StructReader::ListPointer::EntriesAt<AnimClip::VectorKey>(gadPosition.data, gadPosition.offset),
        positionWords / 4, tLocal);
    unsigned int rotationWords = gadRotation.Count();
    Quaternion rot = AnimClip::SampleRotationKeys(
        Gff4::StructReader::ListPointer::EntriesAt<AnimClip::RotationKey>(gadRotation.data, gadRotation.offset),
        rotationWords / 5, tLocal);

    RotateGadDelta(&vec);
    if (blendsGad == 0)
    {
        {
            Math::Vector4f local;
            Math::Vector4f pos;
            pos.v = _mm_add_ps(actor->GetStageLocalPosition(&local)->v, vec.v);
            actor->SetStagePlace(&pos, 0);
        }
        {
            Quaternion product;
            actor->SetStageLocalOrientation(*Quaternion::Multiply(&product, actor->GetStageLocalOrientation(), rot),
                                            false);
        }
        gad.v = vec.v;
        appliedGadRotation = rot;
        return;
    }
    actor->AddBlendGad(weight, &vec.x, &rot.x);
}

// FUNCTION: 0x007DB400
void EC::Cutscene::Actor::ActionPlayAnimation::Update(float dt, float tLocal)
{
    ResetAppliedGad();
    float weight = static_cast<float>(EvalCurve(0, tLocal) / 100.0);
    if (weight < 0.0f)
        weight = 0.0f;
    else if (weight > 1.0f)
        weight = 1.0f;

    if (!isOverrideOrAdditive)
        actor->RemoveAnimationsNotCovering(start + tLocal);

    float clipTime = tLocal;
    float duration = stop - start;
    double lastTime = duration - 0.0010000000474974513;
    if (lastTime < clipTime)
    {
        clipTime = lastTime;
        if (clipTime < 0.0f)
            clipTime = 0.0f;
    }

    bool playing = false;
    for (unsigned int i = 0; i < actor->clipRecords.size(); ++i)
    {
        ClipRecord &record = actor->clipRecords[i];
        if (record.name == actor->player->blendtreeName && record.desc == name28)
        {
            playing = true;
            break;
        }
    }
    clipTime = clipTimeScale * clipTime + clipTimeOffset;
    if (sampledTimeScale > 0.0f)
    {
        static const double s_frameSeconds = 0.03333299979567528;
        int frame = static_cast<int>(tLocal / s_frameSeconds);
        float fraction = static_cast<float>(tLocal - s_frameSeconds * frame);
        clipTime = Gff4::ReadFloat(clipTimeSamples.data, clipTimeSamples.offset + 4 + frame * 4);
        float next = Gff4::ReadFloat(clipTimeSamples.data, clipTimeSamples.offset + 8 + frame * 4);
        float sample = (1.0f - fraction) * clipTime + next * fraction;
        clipTime = sampledTimeScale * sample + clipTimeOffset;
    }
    if (playing)
    {
        actor->SetAnimationWeight(&actor->player->blendtreeName, &name28, weight);
        actor->SetAnimationTime(&actor->player->blendtreeName, &name28, clipTime);
    }
    else
    {
        actor->AddAnimation(&actor->player->blendtreeName, &name28, clipTime);
        AddClip(actor->clipRecords, ClipRecord(actor->player->blendtreeName, name28, start, stop, this));
        actor->SetAnimationWeight(&actor->player->blendtreeName, &name28, weight);
    }
    actor->ResetModel();
    if (!isOverrideOrAdditive)
        actor->animationWeightSum += weight;
    if (appliesGad)
    {
        if (extendsGadAtEnd && tLocal > (stop - start) - 1e-05)
        {
            if (!extendedGadApplied)
            {
                AddExtendedGadAtEnd(weight);
                extendedGadApplied = true;
            }
        }
        else
        {
            ApplyGadStep(tLocal, weight);
        }
    }
    actor->DispatchMappedCreatureAnimationSounds();
    if (actor->model)
    {
        for (unsigned int i = 0; i < emitterTimes.count; ++i)
        {
            if (clipTime == emitterTimes[i] || (clipTime - emitterTimes[i] < dt && clipTime > emitterTimes[i]))
            {
                ECBase::ECString emitter(emitterNames[i]);
                if (!emitter.empty())
                    actor->model->TriggerEmitterBurst(emitter.c_str());
            }
        }
    }
}

// FUNCTION: 0x007D9450
void EC::Cutscene::Actor::ActionPlayAnimation::AddExtendedGadAtEnd(float time)
{
    int positionStart = gadPosition.Count() - 3;
    float z = Gff4::ReadFloat(gadPosition.data, gadPosition.offset + 4 + (positionStart + 2) * 4);
    float y = Gff4::ReadFloat(gadPosition.data, gadPosition.offset + 4 + (positionStart + 1) * 4);
    Math::Vector4f position;
    position.x = Gff4::ReadFloat(gadPosition.data, gadPosition.offset + 4 + positionStart * 4);
    position.y = y;
    position.z = z;

    int rotationStart = gadRotation.Count() - 4;
    Quaternion rotation;
    rotation.x = Gff4::ReadFloat(gadRotation.data, gadRotation.offset + 4 + rotationStart * 4);
    rotation.y = Gff4::ReadFloat(gadRotation.data, gadRotation.offset + 4 + (rotationStart + 1) * 4);
    rotation.z = Gff4::ReadFloat(gadRotation.data, gadRotation.offset + 4 + (rotationStart + 2) * 4);
    rotation.w = Gff4::ReadFloat(gadRotation.data, gadRotation.offset + 4 + (rotationStart + 3) * 4);

    RotateGadDelta(&position);
    float endTime = blendsGad ? time : -1.0f;
    actor->AddExtendedGad(endTime, &position.x, &rotation.x, includeInExtendedGadOrientation);
}

// FUNCTION: 0x007D95C0
EC::Cutscene::Actor::ActionPlayAnimation::~ActionPlayAnimation()
{
    Actor *a = actor;
    a->RemoveAnimation(&a->player->blendtreeName, &name28);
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

// From
// src/Conversation/0x007D98D0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007D98D0
EC::Cutscene::Actor::ActionAnimateFace::~ActionAnimateFace()
{
    EC::Cutscene::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(0, actor->player->playedThrough == false);
        if (actor->player->skipped != false)
        {
            p->CancelFadeOut();
        }
    }
    FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
    m->UnloadAnimSet(&wsA);
    pendingStart = 0;
}

// FUNCTION: 0x007D99B0 WStringMap<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::WStringMap
// FUNCTION: 0x007D9A80 WStringMap<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::~WStringMap

// FUNCTION: 0x007D9B10 std::pair<ECBase::ECString const,EC::Cutscene::Actor::FollowerAniHackEntry>::pair

// FUNCTION: 0x007D9B70 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor *,Core::ListQueue<EC::Cutscene::Actor *> > >::erase

// FUNCTION: 0x007D9C40 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::erase

// FUNCTION: 0x007D9F30 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Erase

// FUNCTION: 0x007D9FF0 Core::ListQueue<EC::Cutscene::Actor *>::operator=

// FUNCTION: 0x007DA020 std::fill<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord>

// FUNCTION: 0x007DA050 std::_Uninit_fill_n<CutscenePlayer::BindRecord*,unsigned int,CutscenePlayer::BindRecord,std::allocator<CutscenePlayer::BindRecord> >

// FUNCTION: 0x007DA0F0
void CutscenePlayer::CollectStepTimes(float prevTime, std::vector<float> &outTimes)
{
    for (unsigned i = 0; i < actors.size(); ++i)
        actors[i]->CollectStepTimes(clock - prevTime, clock, outTimes);
    std::sort(outTimes.begin(), outTimes.end(), std::less<float>());

    bool append = outTimes.empty();
    if (append)
    {
        outTimes.push_back(clock);
        return;
    }
    append = static_cast<ECBase::ECDynArray<float> *>(&outTimes)->Back() + 0.0001 < clock;
    if (append)
        outTimes.push_back(clock);
}

// FUNCTION: 0x007DA4F0
bool EC::Cutscene::Actor::SnapToWalkmesh(float *position)
{
    if (TraceGroundHeight(position, 2.0f))
        return true;
    return TraceGroundHeight(position, 100000.0f);
}

// From
// src/Conversation/0x007DA670_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007DA670
EC::Cutscene::Actor::ActionSound::ActionSound(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : Action(reader, actor)
{
    event = 0;
    playing = 0;
    eventPath = reader->ReadWStringById(Gff4::FieldId::CutsceneActionSoundName, ECBase::ECString());
    if (eventPath.size() != 0)
    {
        ECBase::ECString sub = eventPath.CheckedSubstring(0, eventPath.find(L'/', 0));
        this->actor->player->LoadSoundProject(sub);
        event = new SoundEventInstance();
        if (!event->Resolve(eventPath, false, false, 0) && event != 0)
        {
            delete event;
            event = 0;
        }
        if (event != 0)
        {
            this->actor->soundEmitter.AttachInstance(event);
        }
    }
}

// From
// src/Conversation/0x007DA820_EC_Cutscene_Actor_ActionHeadtracking_ActionHeadtracking.cpp
// FUNCTION: 0x007DA820
EC::Cutscene::Actor::ActionHeadtracking::ActionHeadtracking(Gff4::StructReader *reader, Actor *actor)
    : EC::Cutscene::Actor::Action(reader, actor)
{
    Gff4::TemplateView buf;
    Gff4::Field *field;
    {
        float defaultSpeed = 1.0f;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionHeadtrackSpeed);
        this->turnSpeed = reader->ReadFloat(field, &defaultSpeed);
    }
    {
        unsigned int defaultActor = 0xffffffff;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionHeadtrackTargetID);
        this->targetActorId = reader->ReadDword(field, &defaultActor);
    }
    {
        unsigned char defaultFlag = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionHeadtrackRealignStart);
        this->realignStart = reader->ReadByte(field, &defaultFlag) != 0;
    }
    {
        unsigned char defaultFlag = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionHeadtrackRealignCont);
        this->realignCont = reader->ReadByte(field, &defaultFlag) != 0;
    }
    this->lookAtTime = 0.0f;
}

// From
// src/Conversation/0x007DA950_EC_Cutscene_Actor_ActionMoveSpline_ActionMoveSpline.cpp
// FUNCTION: 0x007DA950
EC::Cutscene::Actor::ActionMoveSpline::ActionMoveSpline(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// From
// src/Conversation/0x007DA970_EC_Cutscene_Actor_ActionRotate_ActionRotate.cpp
// FUNCTION: 0x007DA970
EC::Cutscene::Actor::ActionRotate::ActionRotate(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// FUNCTION: 0x007DA990
EC::Cutscene::Actor::ActionShake::ActionShake(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : Action(reader, actor), noiseTables(0)
{
    shakeType = ReadByteById(reader, Gff4::FieldId::CutsceneActionShakeType, 0);
    noiseSeed = ReadDwordById(reader, Gff4::FieldId::CutsceneActionShakeNoiseSeed, 0);
    noiseFrequency = Gff4::FloatById(*reader, Gff4::FieldId::CutsceneActionShakeNoiseFrequency, 0.0f);
    noiseType = ReadByteById(reader, Gff4::FieldId::CutsceneActionShakeNoiseType, 0);
    noiseCorrelated = ReadByteById(reader, Gff4::FieldId::CutsceneActionShakeNoiseCorrelated, 0) != 0;
    noiseRoughness = Gff4::FloatById(*reader, Gff4::FieldId::CutsceneActionShakeNoiseRoughness, 0.0f);
    rampIn = Gff4::FloatById(*reader, Gff4::FieldId::CutsceneActionShakeNoiseRampIn, 0.0f);
    rampOut = Gff4::FloatById(*reader, Gff4::FieldId::CutsceneActionShakeNoiseRampOut, 0.0f);
    noiseTables.resize(curves.size());
    unsigned int i = 0;
    for (;;)
    {
        unsigned int n = curves.size();
        if (i >= n)
            break;
        unsigned int count;
        CutsceneShake_MakeNoise(start, stop, noiseSeed, noiseFrequency, noiseType, noiseCorrelated, noiseRoughness,
                                rampIn, rampOut, CurveTable(i), &count);
        for (int j = 0; j < (int)count; ++j)
        {
            float *p = *CurveTable(i) + j;
            *p = EvalCurve(i, j * 0.01f) * *p;
        }
        ++i;
    }
}

// From
// src/Conversation/0x007DACA0_EC_Cutscene_Actor_ActionCameraFOV_ActionCameraFOV.cpp
// FUNCTION: 0x007DACA0
EC::Cutscene::Actor::ActionCameraFOV::ActionCameraFOV(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
}

// From
// src/Conversation/0x007DACC0_EC_Cutscene_Actor_ActionLightRadius_ActionLightRadius.cpp
// FUNCTION: 0x007DACC0
EC::Cutscene::Actor::ActionLightRadius::ActionLightRadius(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// From
// src/Conversation/0x007DACE0_EC_Cutscene_Actor_ActionLightIntensity_ActionLightIntensity.cpp
// FUNCTION: 0x007DACE0
EC::Cutscene::Actor::ActionLightIntensity::ActionLightIntensity(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// From
// src/Conversation/0x007DAD00_EC_Cutscene_Actor_ActionLightColor_ActionLightColor.cpp
// FUNCTION: 0x007DAD00
EC::Cutscene::Actor::ActionLightColor::ActionLightColor(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// FUNCTION: 0x007DAD20
EC::Cutscene::Actor::ActionPlayAnimation::ActionPlayAnimation(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), isOverrideOrAdditive(0), sampledTimeScale(0.0f), emitterTimes(0), emitterNames(0),
      extendedGadApplied(false), gad(0.0f, 0.0f, 0.0f)
{
    Gff4::ImageView image;
    Gff4::ListReader list;
    appliedGadRotation.x = 0.0f;
    appliedGadRotation.y = 0.0f;
    appliedGadRotation.z = 0.0f;
    appliedGadRotation.w = 1.0f;
    {
        const wchar_t *s = 0;
        gadPosition.data = 0;
        gadPosition.offset = ~0u;
        gadRotation.data = 0;
        gadRotation.offset = ~0u;
        clipTimeSamples.data = 0;
        clipTimeSamples.offset = ~0u;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimAnimationName);
        name28.Assign(reader->ReadStringPtr(field, &s));
    }
    {
        float f = 0.0f;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimSpeed);
        clipTimeScale = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimStartOffset);
        clipTimeOffset = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimLinkToMovement);
        sampledTimeScale = reader->ReadFloat(field, &f);
    }
    {
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimGadKeysPos);
        Gff4::StructReader::ListPointer listPtr;
        reader->MakeListReader(&listPtr, field);
        gadPosition = listPtr;
    }
    {
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimGadKeysOri);
        Gff4::StructReader::ListPointer listPtr;
        reader->MakeListReader(&listPtr, field);
        gadRotation = listPtr;
    }
    {
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimLinkToMoveDist);
        Gff4::StructReader::ListPointer listPtr;
        reader->MakeListReader(&listPtr, field);
        clipTimeSamples = listPtr;
    }
    {
        unsigned char b = 0;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimPlayGad);
        appliesGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimBlendGad);
        blendsGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimExtendGad);
        extendsGadAtEnd = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionAnimApplyFutureGads);
        includeInExtendedGadOrientation = reader->ReadByte(field, &b) != 0;
    }
    if (appliesGad && sampledTimeScale > 0.0f)
        sampledTimeScale = 0.0f;
    Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
        Animation::AnimationManager::Get()->GetTree(actor->player->blendtree);
    if (tree.target)
    {
        int node = tree.Get()->FindEntryIndex(name28.c_str());
        if (node != -1)
            name44.Assign(tree.Get()->GetNodeClipName(node));
    }
    isOverrideOrAdditive = (Animation::AnimationManager::Get()->IsOverride(name44) ||
                            Animation::AnimationManager::Get()->IsAdditive(name44))
                               ? 1
                               : 0;
    ++actor->playAnimationCount;
    if (!name44.empty())
    {
        ECBase::ECString path(name44);
        path.ReplaceAll(L".ani", L".evt");
        Resources resource = Resources::Find(path, DAT_00AF046C);
        if (resource.resource)
        {
            unsigned size = resource.Size();
            image = Gff4::ImageView(resource.Data(), size);
            if (image.IsValid())
            {
                Gff4::StructReader root;
                image.GetRootStructReader(&root);
                root.ReadListById(&list, Gff4::FieldId::AnimationEventList);
                if (list.first)
                {
                    emitterTimes.Resize(*list.first);
                    emitterNames.Resize(Gff4::ListCount(list));
                    for (unsigned i = 0; i < Gff4::ListCount(list); ++i)
                    {
                        Gff4::StructReader item;
                        item = list.GetStructElement(i);
                        double defaultTime = 0.0;
                        Gff4::Field *time = item.GetTemplateView().GetFieldByIndex(0);
                        double value = item.ReadDouble(time, &defaultTime);
                        emitterTimes[i] = value;
                        const wchar_t *defaultName = 0;
                        Gff4::Field *emitter = item.GetTemplateView().GetFieldByIndex(3);
                        emitterNames[i] = ECBase::ECString(item.ReadStringPtr(emitter, &defaultName));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007DB900
EC::Cutscene::Actor::ActionLinkToActor::ActionLinkToActor(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    Gff4::StructReader *reader = gffStruct;
    Gff4::Field *field;
    {
        unsigned int defaultValue = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionLinkActorTargetID);
        actorId = reader->ReadDword(field, &defaultValue);
    }
    {
        unsigned int defaultValue = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionLinkActorNodeID);
        field4C = reader->ReadDword(field, &defaultValue);
    }
    {
        unsigned char defaultValue = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionLinkActorIsTargetCrust);
        flag49 = reader->ReadByte(field, &defaultValue) != 0;
    }
    {
        unsigned char defaultValue = 0;
        field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionLinkActorUseOffset);
        flag48 = reader->ReadByte(field, &defaultValue) != 0;
    }
}

// From
// src/Conversation/0x007DBA50_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBA50
EC::Cutscene::Actor::ActionChangeVisibility::ActionChangeVisibility(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    Gff4::StructReader *reader = gffStruct;
    Gff4::TemplateView buf;
    unsigned int dflt = 0;
    {
        unsigned char defaultValue = 0;
        Gff4::Field *field =
            reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionChangeVisibilityVisible);
        unsigned char v = reader->ReadByte(field, &defaultValue);
        this->visible = v != 0;
    }
}

// From
// src/Conversation/0x007DBAE0_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBAE0
inline EC::Cutscene::Actor::ActionChangeVisibility::~ActionChangeVisibility()
{
    this->Reset();
}

// FUNCTION: 0x007DBB60
EC::Cutscene::Actor::ActionFrameBufferEffect::ActionFrameBufferEffect(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), effect(0), addedToScreenList(false), keys(0), parameters(0)
{
    ECBase::ECString name(ReadText(reader, Gff4::FieldId::CutsceneActionFrameBufEffectEffectName, 0));
    ECBase::ECDynArray<Renderer::FrameBufferEffect *> loaded(0);
    Renderer::LoadFrameBufferEffects(name, &loaded);
    for (unsigned i = 0; i < loaded.size(); ++i)
    {
        Renderer::FrameBufferEffect *current = loaded[i];
        if (name == current->name)
        {
            effect = loaded[i];
            loaded.RemoveAt(i);
            break;
        }
    }
    loaded.DeleteAll(false);
    if (effect)
    {
        WStringMap<ParameterValue> params((ParameterValue()));
        Gff4::ListReader list = ReadList<true>(reader, Gff4::FieldId::CutsceneActionFrameBufEffectParamList);
        for (unsigned i = 0; i < Gff4::ListCount(list); ++i)
        {
            Gff4::StructReader item = list.GetStructElement(i);
            ECBase::ECString resourceName(ReadText(&item, Gff4::FieldId::CutsceneActionFrameBufEffectParamName, 0));
            float value = ReadReal(&item, Gff4::FieldId::CutsceneActionFrameBufEffectParamValue, 0.0f);
            Renderer::FrameBufferResource *resource = effect->FindResource(&resourceName);
            if (!resource)
                continue;
            unsigned char zero;
            switch (resource->kind)
            {
            case 4: {
                zero = 0;
                signed char channel =
                    Gff4::ByteById(item, Gff4::FieldId::CutsceneActionFrameBufEffectParamVectorIndex, zero);
                if (channel >= 0 && channel <= 3)
                {
                    ParameterValue *__restrict parameter = &params.map[resourceName];
                    parameter->target = dynamic_cast<Renderer::FBVector4fResource *>(resource);
                    parameter->v[channel] = value;
                    zero = 0;
                    parameter->curve[channel] =
                        Gff4::ByteById(item, Gff4::FieldId::CutsceneActionFrameBufEffectParamCurveIndex, zero);
                }
                break;
            }
            case 3: {
                Key key;
                key.resource = dynamic_cast<Renderer::FBFloat32Resource *>(resource);
                key.defaultValue = value;
                zero = 0;
                key.curve = Gff4::ByteById(item, Gff4::FieldId::CutsceneActionFrameBufEffectParamCurveIndex, zero);
                keys.push_back(key);
                break;
            }
            }
        }
        WStringMap<ParameterValue>::Iterator it;
        params.Begin(it);
        while (it.valid)
        {
            parameters.push_back(params.Value(it));
            params.Next(it);
        }
        {
            ECBase::ECString timeName(L"Time");
            timeResource = effect->FindResource(&timeName);
        }
        if (timeResource && timeResource->kind == 5)
            static_cast<Renderer::FBEclipseResource *>(timeResource)->held = true;
        effect->SetEnabled(true);
    }
    else
    {
        effect = 0;
    }
}

// FUNCTION: 0x007DC0D0
EC::Cutscene::Actor::ActionSpeakLine::ActionSpeakLine(Gff4::StructReader *reader, Actor *owner) : Action(reader, owner)
{
    reader->GetLocalisedString(0x16, LocString()).CopyTo(&text);
    const wchar_t *projectName;
    Gff4::TemplateView view;
    {
        const wchar_t *defaultName;
        facialAnimSetName.Assign(
            ReadSpeakLineName(reader, Gff4::FieldId::CutsceneActionSpeakLineLipsynchSet, defaultName, view));
        projectName = ReadSpeakLineName(reader, Gff4::FieldId::CutsceneActionSpeakLineVobank, defaultName, view);
    }
    ECBase::ECString project(projectName);
    Gff4::Field *line;
    {
        unsigned char defaultByte;
        Gff4::TemplateView flagsView;
        line = reader->GetTemplateView(&flagsView)->FindFieldById(Gff4::FieldId::Text);
        playbackAttempted = 0;
        isSpeaking = 0;
        voiceWasPlaying = 0;
        defaultByte = 0;
        Gff4::Field *byte =
            reader->GetTemplateView(&flagsView)->FindFieldById(Gff4::FieldId::CutsceneActionSpeakLineFaHeadMove);
        faHeadMove = reader->ReadByte(byte, &defaultByte);
        defaultByte = 0;
        byte = reader->GetTemplateView(&flagsView)->FindFieldById(Gff4::FieldId::CutsceneActionSpeakLineNoVOIngame);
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

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionSpeakLine::vf18()
{
    return 1;
}

// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(Gff4::StructReader *reader, Actor *actor)
    : EC::Cutscene::Actor::Action(reader, actor)
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    Gff4::TemplateView view;
    {
        const wchar_t *fallback = L"";
        Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::Tag);
        name.Assign(reader->ReadStringPtr(field, &fallback));
    }
    {
        unsigned char fallback = 0;
        Gff4::Field *field =
            reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionStageCameraDefault);
        isDefaultStageCamera = reader->ReadByte(field, &fallback) != 0;
    }
    {
        unsigned char fallback = 0;
        Gff4::Field *field =
            reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionStageCameraHenchman);
        isHenchmanStageCamera = reader->ReadByte(field, &fallback) != 0;
    }
    fov = 60.0f;
    resolved = 0;
}

// FUNCTION: 0x007DC580
EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    Gff4::StructReader *sr = gffStruct;
    this->placedPosition.x = 0.0f;
    this->placedPosition.y = 0.0f;
    this->placedPosition.z = 0.0f;
    this->placedOrientation.x = 0.0f;
    this->placedOrientation.y = 0.0f;
    this->placedOrientation.z = 0.0f;
    this->placedOrientation.w = 1.0f;
    {
        const wchar_t *fallback = L"";
        Gff4::Field *field = sr->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::Tag);
        placeTag.Assign(sr->ReadStringPtr(field, &fallback));
    }
    {
        const wchar_t *fallback = L"";
        Gff4::Field *field = sr->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionStagePlaceLookAt);
        lookAtTag.Assign(sr->ReadStringPtr(field, &fallback));
    }
    this->resolved = 0;
}

// FUNCTION: 0x007DC690 EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace

// FUNCTION: 0x007DC720
void EC::Cutscene::Actor::ActionJumpToPlace::Update(float dt, float tLocal)
{
    if (!resolved)
    {
        CutscenePlayer *player = actor->player;
        _ReadBarrier();
        Stage &stage = player->stage;
        if (stage.IsValid())
        {
            Math::Vector4f &position = placedPosition;
            Quaternion &orientation = placedOrientation;
            __m128 targetPosition;
            if (stage.GetPlacePose(&placeTag, &position, &orientation) && !lookAtTag.empty())
            {
                bool gotTarget = false;
                {
                    Math::Vector4f target(0.0f, 0.0f, 0.0f);
                    Quaternion targetOrientation;
                    if (actor->player->stage.GetPlacePose(&lookAtTag, &target, &targetOrientation))
                    {
                        targetPosition = target.v;
                        gotTarget = true;
                    }
                }
                if (gotTarget)
                {
                    Math::Vector4f direction;
                    direction.v = _mm_sub_ps(targetPosition, position.v);
                    Math::Vector4f axis(0.0f, 0.0f, 1.0f);
                    const float angle = static_cast<float>(Vector3::ToAngle(direction) * 0.017453279346227646);
                    __declspec(align(16)) Quaternion rotation;
                    Quaternion *facing = rotation.FromAxisAngle(&axis.x, angle);
                    orientation.Math::VectorUA4f::VectorUA4f(facing);
                }
            }

            CutscenePlayer *current = actor->player;
            {
                Math::Vector4f rotated;
                Math::Vector4f *result = Quaternion::RotateVector(&rotated, &current->stageOrientation, &position);
                position.v = _mm_add_ps(_mm_load_ps(&result->x), current->stagePosition.v);
            }
            actor->SnapToWalkmesh(&position.x);
        }
        resolved = 1;
    }
    actor->SetModelPlace(&placedPosition, true);
    actor->SetStageLocalOrientation(placedOrientation, true);
}

// From src/Conversation/0x007DC890_EC_Cutscene_Actor_Action_GetGroundDelta.cpp
// FUNCTION: 0x007DC890
float EC::Cutscene::Actor::Action::GetGroundDelta(ECBase::ECString *placePosition)
{
    Math::Vector4f *sp = &actor->player->stagePosition;
    Math::Vector4f place, rot;
    Math::Vector4f *pp = actor->GetStagePlacePosition(&place, placePosition);
    Math::Vector4f *r = Quaternion::RotateVector(&rot, &actor->player->stageOrientation, pp);
    place.v = _mm_add_ps(_mm_load_ps(&r->x), sp->v);
    rot.x = place.x;
    rot.y = place.y;
    rot.z = place.z;
    if (actor->SnapToWalkmesh(&rot.x))
    {
        return rot.z - place.z;
    }
    return 0.0f;
}

// FUNCTION: 0x007DC940
EC::Cutscene::Actor::ActionMakeActiveCamera::ActionMakeActiveCamera(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    Gff4::StructReader *reader = gffStruct;
    unsigned int defaultId = ~0u;
    Gff4::Field *field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionActiveCameraActorID);
    this->cameraActorId = reader->ReadDword(field, &defaultId);
}

// From
// src/Conversation/0x007DC9D0_EC_Cutscene_Actor_ActionTogglePhysics_ActionTogglePhysics.cpp
// FUNCTION: 0x007DC9D0
EC::Cutscene::Actor::ActionTogglePhysics::ActionTogglePhysics(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    unsigned char defaultValue = 0;
    Gff4::StructReader *reader = gffStruct;
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionToggleClothPhysics);
    unsigned char v = reader->ReadByte(field, (&defaultValue));
    this->clothPhysics = (v != 0);
}

// From
// src/Conversation/0x007DCA60_EC_Cutscene_Actor_ActionSetGore_ActionSetGore.cpp
// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    float dflt = 0.0f;
    Gff4::StructReader *reader = gffStruct;
    Gff4::Field *field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::CutsceneActionSetGore);
    gore = reader->ReadFloat(field, &dflt);
}

// From
// src/Conversation/0x007DCAF0_EC_Cutscene_Actor_ActionSetFog_ActionSetFog.cpp
// FUNCTION: 0x007DCAF0
EC::Cutscene::Actor::ActionSetFog::ActionSetFog(Gff4::StructReader *gffStruct, Actor *actor) : Action(gffStruct, actor)
{
    Gff4::StructReader *reader = gffStruct;
    unsigned char flag = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogEnabled);
    enabled = reader->ReadByte(field, &flag) != 0;
    Math::Vector4f def(0.0f, 0.0f, 0.0f);
    {
        Math::Vector4f vec;
        reader->ReadFloatVector3(&vec, reader->GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogColor), &def.x);
        fog.value = vec.v;
    }
    float d = 0.0f;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogIntensity);
    intensity = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogCap);
    cap = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::AtmoFogZenith);
    zenith = reader->ReadFloat(field, &d);
}

// From
// src/Conversation/0x007DCC60_EC_Cutscene_Actor_ActionSkipMarker_ActionSkipMarker.cpp
// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    if (actor->player->runTime == 0.0f || actor->player->runTime > start)
    {
        actor->player->skipMarkers.push_back(start);
        std::vector<float> &keys = actor->player->skipMarkers;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}

// From
// src/Conversation/0x007DCD30_EC_Cutscene_Actor_ActionSnapToWalkmesh_ActionSnapToWalkmesh.cpp
// FUNCTION: 0x007DCD30
EC::Cutscene::Actor::ActionSnapToWalkmesh::ActionSnapToWalkmesh(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}

// From
// src/Conversation/0x007DCD50_EC_Cutscene_Actor_ActionSnapToWalkmesh_Update.cpp
// FUNCTION: 0x007DCD50
void EC::Cutscene::Actor::ActionSnapToWalkmesh::Update(float dt, float tLocal)
{
    Math::Vector4f base, stage, delta;
    {
        Math::Vector4f pos = actor->GetPosition();
        if (!actor->SnapToWalkmesh(&pos.x))
            return;

        base.x = actor->basePosition.x;
        base.y = actor->basePosition.y;
        base.z = actor->basePosition.z;
        actor->GetStageLocalPosition(&stage);
        delta = pos - actor->GetPosition();
    }

    Place(actor, base + delta, 1);
    Place(actor, stage + delta, 0);
}

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(Gff4::StructReader *gffStruct,
                                                                                  Actor *actor)
    : Action(gffStruct, actor)
{
}

// FUNCTION: 0x007DCE30 EC::Cutscene::Actor::ActionLightIntensity::`scalar deleting destructor'

// From
// src/Conversation/0x007DCE50_EC_Cutscene_Actor_ActionDrawWeapon_ActionDrawWeapon.cpp
// FUNCTION: 0x007DCE50
EC::Cutscene::Actor::ActionDrawWeapon::ActionDrawWeapon(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    Gff4::TemplateView view;
    Gff4::StructReader *reader = gffStruct;
    unsigned char def = 0;
    Gff4::Field *f1 = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionDrawWeaponMain);
    unsigned char a = reader->ReadByte(f1, &def);
    drawMain = a != 0;
    def = 0;
    Gff4::Field *f2 = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionDrawWeaponOff);
    unsigned char b = reader->ReadByte(f2, &def);
    drawOff = b != 0;
}

// From
// src/Conversation/0x007DCF20_EC_Cutscene_Actor_ActionPlayMovie_ActionPlayMovie.cpp
// FUNCTION: 0x007DCF20
EC::Cutscene::Actor::ActionPlayMovie::ActionPlayMovie(Gff4::StructReader *reader, Actor *actorArg)
    : Action(reader, actorArg)
{
    {
        const wchar_t *fallback = L"";
        Gff4::TemplateView local;
        Gff4::Field *field = reader->GetTemplateView(&local)->FindFieldById(Gff4::FieldId::CutsceneActionPlayMovie);
        const wchar_t *str = reader->ReadStringPtr(field, &fallback);
        path.Assign(str);
    }
    if (static_cast<int>(path.find(L'.', 0)) < 0)
    {
        path = path + L".bik";
    }
    if (static_cast<int>(path.find(L':', 0)) < 0)
    {
        ECResMan::Manager()->ResolveFilePath(&path);
    }
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = g_graphics->GetMoviePlayer();
        m->Preload(&path);
    }
    movieStarted = 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionPlayMovie::vf18()
{
    return 1;
}

// From
// src/Conversation/0x007DD1B0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionAnimateFace::vf18()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::Cutscene::Actor::ActionAnimateFace::Reset()
{
}

// FUNCTION: 0x007DD1B0
EC::Cutscene::Actor::ActionAnimateFace::ActionAnimateFace(Gff4::StructReader *gffStruct, EC::Cutscene::Actor *actor)
    : Action(gffStruct, actor)
{

    Gff4::StructReader *reader = gffStruct;
    reader->GetLocalisedString(0x16, LocString()).CopyTo(&loc68);
    {
        unsigned long id = loc68.stringId;
        wsB = ECBase::ECString(id, 0) + L"_m";
    }
    pendingStart = 0;
    headMove = 0;
    int view;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionSpeakLineFaHeadMove);
    if (field != 0)
    {
        unsigned char defaultValue = 0;
        field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::CutsceneActionSpeakLineFaHeadMove);
        unsigned char b = reader->ReadByte(field, &defaultValue);
        headMove = b;
    }
    wsA = wsB;
    if (wsA.size() != 0 && wsB.size() != 0)
    {
        FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
        m->LoadAnimSet(&wsA);
    }
    stop = 1e+10f;
}

// FUNCTION: 0x007DDA00
void EC::Cutscene::Actor::AddOverlayTree()
{
    ECBase::ECString name;
    if (g_rules->GetString(2, appearanceType, 0x4375dac6, &name))
        AddAnimationTree(&name);
}

// FUNCTION: 0x007DD8D0
void EC::Cutscene::Actor::AddAnimationTree(const ECBase::ECString *animName)
{
    if (model != 0)
    {
        Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree = mgr->GetTree(*animName);
        if (tree.target != 0)
        {
            model->AsAnimatable()->AddAnimationTree(tree);
        }
        return;
    }
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                AnimBase *base = creature->GetAnimation();
                base->AddTree(*animName, 5);
            }
        }
    }
    else if (assembledEntity != 0)
    {
        assembledEntity->AddTree(*animName, 5);
    }
}

// FUNCTION: 0x007DDAA0
EC::Cutscene::Actor::Action *EC::Cutscene::Actor::CreateAction(Gff4::StructReader *reader)
{
    Gff4::TemplateView view;
    unsigned char def = 0;
    Action *action = 0;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::CutsceneActionType);
    unsigned char type = reader->ReadByte(field, &def);
    switch (type)
    {
    case 31:
        action = new ActionSound(reader, this);
        break;
    case 11:
        action = new ActionMakeActiveCamera(reader, this);
        break;
    case 17:
        action = new ActionMoveSpline(reader, this);
        break;
    case 18:
        action = new ActionRotate(reader, this);
        break;
    case 20:
        action = new ActionShake(reader, this);
        break;
    case 28:
        action = new ActionHeadtracking(reader, this);
        break;
    case 13:
        action = new ActionCameraFOV(reader, this);
        break;
    case 33:
        action = new ActionLightRadius(reader, this);
        break;
    case 34:
        action = new ActionLightIntensity(reader, this);
        break;
    case 35:
        action = new ActionLightColor(reader, this);
        break;
    case 4:
        action = new ActionPlayAnimation(reader, this);
        break;
    case 27:
        action = new ActionLinkToActor(reader, this);
        break;
    case 32:
        action = new ActionChangeVisibility(reader, this);
        break;
    case 19:
        action = new ActionFrameBufferEffect(reader, this);
        break;
    case 23:
        action = new ActionSpeakLine(reader, this);
        break;
    case 24:
        action = new ActionJumpToCamera(reader, this);
        break;
    case 25:
        action = new ActionJumpToPlace(reader, this);
        break;
    case 36:
        action = new ActionTogglePhysics(reader, this);
        break;
    case 38:
        action = new ActionSnapToWalkmesh(reader, this);
        break;
    case 39:
        action = new ActionOrientationFollowsCurve(reader, this);
        break;
    case 41:
        action = new ActionDrawWeapon(reader, this);
        break;
    case 42:
        action = new ActionPlayMovie(reader, this);
        break;
    case 43:
        action = new ActionAutoAdjustHeight(reader, this);
        break;
    case 44:
        action = new ActionAnimateFace(reader, this);
        break;
    case 45:
        action = new ActionSetGore(reader, this);
        break;
    case 46:
        action = new ActionSetFog(reader, this);
        break;
    case 47:
        action = new ActionSkipMarker(reader, this);
        break;
    }
    return action;
}

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString &primaryPlace,
                                                                ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces,
                                                                unsigned int *lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor *primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0)
    {
        total = GetGroundDelta(&primaryPlace) + 0.0;
        if (*lookingAtType == 1)
        {
            total = primaryActor->GetHeight() - 1.75 + total;
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i)
    {
        Actor *found = actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], start);
        if (found != 0)
        {
            total = GetGroundDelta(&secondaryPlaces[i]) + total;
            if (*lookingAtType == 1)
            {
                total = found->GetHeight() - 1.75 + total;
            }
            ++count;
        }
    }
    float avg = total;
    if (count > 0)
    {
        avg = total / count;
    }
    __m128 current = position.v;
    Math::Vector4f delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    position.v = _mm_add_ps(current, delta.v);
}

// FUNCTION: 0x007DE220
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtPitch(ECBase::ECString &placeA, ECBase::ECString &placeB,
                                                               ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces)
{
    Actor *target = actor->player->FindActorJumpedToPlaceAt(placeB, start);
    Actor *source = actor->player->FindActorJumpedToPlaceAt(placeA, start);
    if (target && source)
    {
        float sourceHeight = source->GetHeight();
        float targetHeight = target->GetHeight();
        float sourceGround = GetGroundDelta(&placeA);
        float targetGround = GetGroundDelta(&placeB);

        Math::Vector4f sourceWorld;
        __m128 targetWorld;
        Math::Vector4f targetPlace;
        Math::Vector4f sourcePlace;
        actor->GetStagePlacePosition(&targetPlace, &placeB);
        actor->GetStagePlacePosition(&sourcePlace, &placeA);

        CutscenePlayer *p = actor->player;
        {
            Math::Vector4f sum;
            F32vec4 rotated(Quaternion::RotateVector(&Math::Vector4f(), &p->stageOrientation, &targetPlace)->v);
            __m128 offset = p->stagePosition.v;
            _ReadBarrier();
            p = actor->player;
            _mm_store_ps(&sum.x, _mm_add_ps(rotated, offset));
            targetWorld = sum.v;
        }
        sourceWorld.v = _mm_add_ps(p->stagePosition.v,
                                   Quaternion::RotateVector(&sourceWorld, &p->stageOrientation, &sourcePlace)->v);

        float dz = position.z - sourceWorld.z;
        {
            Math::Vector4f toTarget;
            toTarget.v = _mm_sub_ps(targetWorld, _mm_load_ps(&position.x));
            float ratio = static_cast<float>(sourceHeight / 1.75);
            float product = dz * ratio;
            float diff = product - dz;
            dz = diff + sourceGround;
            Math::Vector4f yAxis;
            Vector3::ProjectOnto(&sourceWorld, &toTarget, orientation.GetYAxis(&yAxis));
        }
        double delta = static_cast<float>(targetHeight - 1.75 + targetGround) - static_cast<double>(dz);
        float zero = 0;
        float sum = sourceWorld.x * sourceWorld.x + sourceWorld.y * sourceWorld.y + zero * zero;
        float distance = sqrtf(sum);
        double angle = atan(static_cast<double>(static_cast<float>(delta / distance)));
        Quaternion pitch;
        {
            Math::Vector4f xAxis;
            pitch.FromAxisAngle(&orientation.GetXAxis(&xAxis)->x, angle);
        }
        position.z += dz;
        {
            Quaternion result;
            orientation = *Quaternion::Multiply(&result, pitch, orientation);
        }
    }
}

// FUNCTION: 0x007DE460 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,Multithreading::SynchSafePointer<Animation::AnimationTree> > >::_Hash
// From src/Conversation/0x007DE970_EC_Cutscene_Actor_SetModel.cpp
// FUNCTION: 0x007DE4E0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::erase

// FUNCTION: 0x007DE5B0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::_Insert

// FUNCTION: 0x007DE7B0 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::_Buynode

// FUNCTION: 0x007DE860 std::vector<CutscenePlayer::BindRecord>::_Tidy

// FUNCTION: 0x007DE8B0 std::vector<CutscenePlayer::BindRecord>::_Ufill

// FUNCTION: 0x007DE8F0 std::vector<CutscenePlayer::BindRecord>::erase

// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject *newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0)
    {
        CCCreature *mc = GetMappedCreature();
        if (mc != 0)
        {
            mc->ResetVisualState();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned)
    {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree);
    ECBase::ECDynArray<GraphicsStructures::ILight *> *lv = GetModelComponents();
    if (lv != 0)
    {
        unsigned i;
        unsigned count = lv->size();
        i = 0;
        if (i < count)
            do
            {
                (*lv)[i]->MarkPriority();
                ++i;
            } while (i < count);
    }
}

// FUNCTION: 0x007E1910
void CutscenePlayer::Load(StructReader *reader, bool loadResources)
{
    unsigned char flagDefault;
    warmUp = 0;
    animatic.Assign(ReadText(reader, Gff4::FieldId::CutsceneAnimatic, L""));
    if (!scene)
    {
        if (g_clientExoApp && g_clientExoApp->GetModule())
            area = g_clientExoApp->GetModule()->CurrentArea();
        if (area)
            scene = area->scene;
        if (!scene)
            scene = g_graphics->GetCurrentScene();
        if (ReadFlag(reader, Gff4::FieldId::CutsceneAreaRequired, 1, flagDefault))
        {
            if (!scene || !area)
            {
                state = 6;
                return;
            }
        }
        if (area)
            ReadFlag(reader, Gff4::FieldId::CutsceneAreaRequired, 1, flagDefault);
    }
    stageResRef.Assign(ReadText(reader, Gff4::FieldId::CutsceneStageResRef, L""));
    {
        float zero = 0.0f;
        runTime = reader->ReadFloat(FieldById(reader, Gff4::FieldId::CutsceneRunTime), &zero);
    }
    if (!GetEclipseGame() || GetEclipseGame()->captureFrameRate == 0.0f)
    {
        unsigned frameRate = 30;
        fps = static_cast<float>(reader->ReadDword(FieldById(reader, Gff4::FieldId::CutsceneFPS), &frameRate));
    }
    lastFrame = static_cast<int>(fps * runTime);
    endScript.Assign(ReadText(reader, Gff4::FieldId::CutsceneEndScript, L""));
    blendtree = reader->ReadWStringById(Gff4::FieldId::CutsceneBlendtree, L"");
    if (blendtree.size() > 4)
        blendtreeName = blendtree.Left(blendtree.size() - 4);

    if (loadResources)
    {
        StructReader::ListPointer list;
        reader->MakeListReader(&list, FieldById(reader, Gff4::FieldId::CutsceneResources));
        unsigned i = 0;
        char *data = list.data;
        unsigned offset = list.offset + 4;
        for (; i < list.Count(); ++i, offset += 4, data = list.data)
        {
            const wchar_t *filename = Gff4::ReadStringPtrAt(data, offset);
            Resources handle = Resources::FindNoWait(filename, DAT_00AF0468);
            if (handle.resource)
            {
                preloads.push_back(handle);
            }
            else
            {
                ECString resourceName(filename);
                handle = Resources::FindNoWait(resourceName + L".xml", DAT_00AF0468);
                if (handle.resource)
                    preloads.push_back(handle);
            }
        }
    }

    Gff4::ListReader actorList = ReadList<false>(reader, Gff4::FieldId::CutsceneActors);
    for (unsigned i = 0; i < Gff4::ListCount(actorList); ++i)
    {
        StructReader actor = actorList.GetStructElement(i);
        if (actor.dataPtr)
            AddActor(&actor);
    }
    {
        Gff4::ListReader curves = ReadList<true>(reader, Gff4::FieldId::CutsceneLodCurves);
        lodCurves.resize(Gff4::ListCount(curves));
        for (unsigned i = 0; i < Gff4::ListCount(curves); ++i)
            lodCurves[i] = new EC::Cutscene::Curve(&curves.GetStructElement(i));
    }
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        Math::Vector4f position;
        reader->ReadFloatVector3(&position, FieldById(reader, Gff4::FieldId::CutsceneLodOriginPos), &origin.x);
        lodOriginPos.v = position.v;
        // A 4-aligned slot (Math::Vector4f would be 16-aligned and move the frame).
        Quaternion ori;
        Math::Vector4f *__restrict q =
            reader->ReadFloatVector4ById(&ori, Gff4::FieldId::CutsceneLodOriginOri, Quaternion::UnitW());
        lodOriginOri.x = q->x;
        lodOriginOri.y = q->y;
        lodOriginOri.z = q->z;
        lodOriginOri.w = q->w;
    }
    henchmanActions = ReadActionList(reader, Gff4::FieldId::CutsceneHenchmanActions);
    henchmanTag = reader->ReadWStringById(Gff4::FieldId::CutsceneHenchmanTag, ECString());
    animSoundEvents = ReadFlag(reader, Gff4::FieldId::CutsceneAnimSoundEvents, 1, flagDefault);
    playUntilVoCompletes = ReadFlag(reader, Gff4::FieldId::CutscenePlayUntilVoCompletes, 0, flagDefault);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = ReadFlag(reader, Gff4::FieldId::CutsceneEnableLevelFbes, 1, flagDefault);
    savedShadowRangeSq = g_shadowRangeOverrideSq;
    float range = ReadReal(reader, Gff4::FieldId::CutsceneShadowRadius, 30.0f);
    if (range > 0.0f)
        g_shadowRangeOverrideSq = range * range;
    lightOcclusion = ReadFlag(reader, Gff4::FieldId::CutsceneLightOcclusion, 0, flagDefault);
    state = 0;
}

// FUNCTION: 0x007E0990 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::insert

// FUNCTION: 0x007E0B50 std::vector<CutscenePlayer::BindRecord>::resize

// FUNCTION: 0x007E0C70 std::vector<CutscenePlayer::BindRecord>::insert

// FUNCTION: 0x007E0D20
EC::Cutscene::Actor *CutscenePlayer::AddActor(Gff4::StructReader *gff4Struct)
{
    EC::Cutscene::Actor *actor = new EC::Cutscene::Actor(gff4Struct, this);
    if (actor->actorId != -1)
    {
        actors.push_back(actor);
        return actor;
    }
    delete actor;
    return 0;
}

static inline const wchar_t *ReadActorString(Gff4::StructReader *r, unsigned id)
{
    Gff4::TemplateView view;
    const wchar_t *fallback = L"";
    Gff4::Field *field = r->GetTemplateView(&view)->FindFieldById(id);
    return r->ReadStringPtr(field, &fallback);
}

static inline void ReadActorPosition(Gff4::StructReader *r, unsigned posId, Math::Vector4f &position)
{
    Math::Vector4f out;
    Gff4::TemplateView view;
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    r->ReadFloatVector3(&out, r->GetTemplateView(&view)->FindFieldById(posId), &zero.x);
    position.v = out.v;
}

static inline void ReadActorOrientation(Gff4::StructReader *r, unsigned oriId, Quaternion &orientation)
{
    Math::Vector4f out;
    Math::Vector4f identity(0.0f, 0.0f, 0.0f, 1.0f);
    Math::Vector4f *__restrict q = r->ReadFloatVector4ById(&out, oriId, &identity);
    orientation.x = q->x;
    orientation.y = q->y;
    orientation.z = q->z;
    orientation.w = q->w;
}

static inline void ReadActionEntry(const Gff4::ListPtr &list, const Gff4::GenericListEntry &entry,
                                   Gff4::StructReader &reader)
{
    Gff4::GenericRef ref;
    unsigned int offset;
    memcpy(&offset, &entry.offset, sizeof(offset));
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = entry.type;
    ref.GetStructReader(&reader);
}

// FUNCTION: 0x007DF6B0 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::insert

// FUNCTION: 0x007DF8B0 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::insert

// FUNCTION: 0x007DF970 std::vector<CutscenePlayer::BindRecord>::_Insert_n

// FUNCTION: 0x007DFC60
EC::Cutscene::Actor::Actor(Gff4::StructReader *r, CutscenePlayer *p)
    : actorId(-1), room(-1), travelSlope(0.0f, 0.0f, 0.0f), cameraTarget(-1), cameraTargetActor(0),
      basePosition(0.0f, 0.0f, 0.0f), baseOrientation(0, 0, 0, 1), position(0.0f, 0.0f, 0.0f), orientation(0, 0, 0, 1),
      stepStartPosition(0.0f, 0.0f, 0.0f), originPos(0.0f, 0.0f, 0.0f), originOri(0, 0, 0, 1),
      finalPos(0.0f, 0.0f, 0.0f), finalOri(0, 0, 0, 1), clipTravelPosition(0.0f, 0.0f, 0.0f),
      clipTravelOrientation(0, 0, 0, 1), player(p), model(0),
      member168(Multithreading::SynchSafePointer<Animation::AnimationTree>(0)), playAnimationCount(0), bound(false),
      modelNotOwned(false), boundPlaceableId(-1), mappedCreatureId(-1), assembledEntity(0), appearanceType(0xffff),
      treeName(player->blendtreeName), poseTimeIn(0.0f), transitionLength(0.0f), posePlaying(false),
      transitionPlaying(false), previousPosePlaying(false), followerRuleApplied(false), followerEntryFound(false),
      bindRecord(0), crustActorIds(0), crustApplied(false), modelScale(1.0f), lightSubsetCell(-2), actions(0),
      clipRecords(0), blendList(0), extendedList(0)
{
    unsigned char byteDefault;
    name.Assign(ReadActorString(r, Gff4::FieldId::Name));
    actorId = ReadDwordById(r, Gff4::FieldId::CutsceneActorID, ~0u);
    byteDefault = 0;
    master = Gff4::ByteById(*r, Gff4::FieldId::CutsceneActorMaster, byteDefault) != 0;
    modelResRef.Assign(ReadActorString(r, Gff4::FieldId::CutsceneActorModelResRef));
    creatureResRef.Assign(ReadActorString(r, Gff4::FieldId::CutsceneActorCreatureResRef));
    mappingTag.Assign(ReadActorString(r, Gff4::FieldId::CutsceneActorMappingTag));
    byteDefault = 0;
    mappingRequired = Gff4::ByteById(*r, Gff4::FieldId::CutsceneActorMappingRequired, byteDefault) != 0;

    ReadActorPosition(r, Gff4::FieldId::CutsceneActorOriginPos, originPos);
    ReadActorOrientation(r, Gff4::FieldId::CutsceneActorOriginOri, originOri);
    ReadActorPosition(r, Gff4::FieldId::CutsceneActorFinalPos, finalPos);
    ReadActorOrientation(r, Gff4::FieldId::CutsceneActorFinalOri, finalOri);
    cameraTarget = ReadDwordById(r, Gff4::FieldId::CutsceneActorCameraTarget, ~0u);
    byteDefault = 255;
    inventoryMask = Gff4::ByteById(*r, Gff4::FieldId::CutsceneActorInventory, byteDefault);
    pose = ReadDwordById(r, Gff4::FieldId::CutsceneActorPose, ~0u);
    poseSpeed = Gff4::FloatById(*r, Gff4::FieldId::CutsceneActorPoseSpeed, 1.0f);
    byteDefault = 1;
    poseHumanoid = Gff4::ByteById(*r, Gff4::FieldId::CutsceneActorPoseHumanoid, byteDefault) != 0;
    transitionDelay = Gff4::FloatById(*r, Gff4::FieldId::CutsceneActorTransitionDelay, 0.0f);
    previousPose = ReadDwordById(r, Gff4::FieldId::CutsceneActorPreviousPose, ~0u);
    usesPose = pose != -1;
    ECBase::ECString::Format(&poseClip, L"pose_%d", pose);
    ambientAnimPattern = ReadDwordById(r, Gff4::FieldId::CutsceneActorAmbientAnim, ~0u);
    crustTarget = ReadDwordById(r, Gff4::FieldId::CutsceneActionApplycrustTargetID, ~0u);
    lod = ReadDwordById(r, Gff4::FieldId::CutsceneActorLod, 0);
    modelScale = Gff4::FloatById(*r, Gff4::FieldId::CutsceneActorModelScale, 1.0f);

    {
        Gff4::ListPtr list;
        Gff4::StructReader action;
        r->GetListPtrById(&list, Gff4::FieldId::CutsceneActorActionQueue);
        lookAt = 0;
        hasHeadtrackingAction = false;
        headtrackingCacheValid = false;
        realignWanted = false;
        realignSkipsToleranceTest = false;
        realigned = false;
        realignForced = false;
        movedThisStep = false;
        nextRealignTime = 0.0f;
        unsigned i = 0;
        const Gff4::GenericListEntry *entry = list.Entries();
        for (; i < list.Count(); ++i, ++entry)
        {
            ReadActionEntry(list, *entry, action);
            if (action.dataPtr)
                AddAction(&action);
        }
    }
}

// FUNCTION: 0x007DEAC0
EC::Cutscene::Actor::Action *EC::Cutscene::Actor::AddAction(Gff4::StructReader *reader)
{
    Action *action = CreateAction(reader);
    if (action != 0)
    {
        actions.push_back(action);
    }
    return action;
}

// FUNCTION: 0x007DEAF0
void EC::Cutscene::Actor::ActionJumpToCamera::PlaceStageCamera()
{
    ECBase::ECString firstTag;
    ECBase::ECString secondTag;
    ECBase::ECDynArray<ECBase::ECString> lookTargets(0);
    unsigned int lookType = 0;

    if (actor->player->stage.GetCameraPose(name, position, orientation, fov, firstTag, secondTag, lookTargets,
                                           lookType))
    {
        CutscenePlayer *player = actor->player;
        const Math::Vector4f &translation = player->stagePosition;
        {
            Math::Vector4f rotated;
            Math::Vector4f *result = Quaternion::RotateVector(&rotated, &player->stageOrientation, &position);
            _mm_store_ps(&position.x, _mm_add_ps(translation.v, result->v));
        }
        {
            Quaternion result;
            orientation = *Quaternion::Multiply(&result, actor->player->stageOrientation, orientation);
        }
        if (lookType == 2)
            ApplyLookAtPitch(firstTag, secondTag, lookTargets);
        else if (lookType == 1 || lookType == 3)
            ApplyLookAtHeight(secondTag, lookTargets, &lookType);
    }
}

// FUNCTION: 0x007DECB0 stdext::hash_map<ECBase::ECString,Multithreading::SynchSafePointer<Animation::AnimationTree>,ECBase::ECHashParams<ECBase::ECString> >::~hash_map

static inline void CopyPosition(CutscenePlayer::BindRecord::Float3 &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

// the area's chunk manager, read through an inline accessor (Update reloads the
// area for the second store)
static inline EC::ChunkManager *AreaChunkManager(CCArea *area)
{
    return area->chunkManager_658;
}

// FUNCTION: 0x007DED30 std::_Tree<std::_Tmap_traits<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry> >::insert

// FUNCTION: 0x007DEEE0 std::_Tree<std::_Tmap_traits<EC::Cutscene::Actor*,Core::ListQueue<EC::Cutscene::Actor*> > >::_Insert

// FUNCTION: 0x007DF0E0 ECBase::ECDynArray<CutscenePlayer::BindRecord>::~ECDynArray

// FUNCTION: 0x007DF0F0 std::vector<CutscenePlayer::BindRecord>::_Umove<CutscenePlayer::BindRecord*>

// FUNCTION: 0x007DF120
void CutscenePlayer::ApplyHenchmanActions()
{
    if (henchmanActor)
    {
        for (int i = henchmanActor->actions.size() - 1; i > 0; --i)
        {
            if (henchmanActor->actions[i]->type == 4)
                henchmanActor->actions.RemoveAt(i);
        }
        for (unsigned int i = 0; i < henchmanActions.Count(); ++i)
        {
            Gff4::ImageView image(henchmanActions.image, henchmanActions.imageSize);
            _WriteBarrier();
            unsigned int value = henchmanActions.Entries()[i].offset;
            Gff4::GenericRef ref;
            ref.image = image.data;
            ref.typeIndex = henchmanActions.Entries()[i].type;
            ref.imageSize = image.size;
            ref.a = value;
            Gff4::StructReader reader;
            ref.GetStructReader(&reader);
            if (reader.dataPtr)
                henchmanActor->AddAction(&reader);
        }
        for (unsigned int j = 0; j < actors.size(); ++j)
        {
            EC::Cutscene::Actor *a = actors[j];
            for (int k = a->actions.size() - 1; k >= 0; --k)
            {
                EC::Cutscene::Actor::Action *local = a->actions[k];
                if (local->type == 0x1c &&
                    static_cast<EC::Cutscene::Actor::ActionHeadtracking *>(local)->targetActorId ==
                        static_cast<int>(0xee6b2800))
                {
                    if (a == henchmanActor)
                    {
                        EC::Cutscene::Actor::Action *removed = local;
                        a->actions.RemoveValue(removed);
                    }
                    else
                    {
                        static_cast<EC::Cutscene::Actor::ActionHeadtracking *>(local)->targetActorId =
                            henchmanActor->actorId;
                    }
                }
            }
        }
    }
}

static __forceinline void InitStageCamera(EC::Cutscene::Actor::ActionJumpToCamera *self)
{
    EC::Cutscene::Actor *owner = self->actor;
    CutscenePlayer *player = owner->player;
    _ReadBarrier();
    const Gff4::FileHeader *header = player->stage.data;
    if (!header || player->stage.size <= sizeof(Gff4::FileHeader) || header->magic != 0x20464647)
        return;
    if (self->firstFrame)
    {
        if (header->version != 0x302e3456)
            return;
    }
    else if (header->version != 0x302e3456)
    {
        return;
    }

    if (self->isHenchmanStageCamera)
    {
        EC::Cutscene::Actor *henchman = player->henchmanActor;
        if (henchman)
        {
            ECBase::ECDynArray<EC::Cutscene::Actor::Action *> &actions = henchman->actions;
            for (unsigned index = 0; index < actions.size(); ++index)
            {
                if (actions[index]->type == 0x19)
                {
                    EC::Cutscene::Actor::Action *action = *actions.At(index);
                    const ECBase::ECString &place =
                        static_cast<EC::Cutscene::Actor::ActionJumpToPlace *>(action)->placeTag;
                    self->name = self->actor->player->stage.GetPlaceDefaultCamera(place);
                    break;
                }
            }
        }
        else
        {
            self->name.Assign(L"");
        }
    }
    else if (self->isDefaultStageCamera)
    {
        self->name = owner->player->stage.GetPlaceDefaultCamera(self->name);
    }
    self->PlaceStageCamera();
}

// FUNCTION: 0x007DF2F0
void EC::Cutscene::Actor::ActionJumpToCamera::Update(float dt, float tLocal)
{
    if (!resolved)
    {
        InitStageCamera(this);
        resolved = true;
    }

    actor->SetModelPlace(&position, true);
    actor->SetOrientation(orientation, true);
    actor->fov = fov;
}

// FUNCTION: 0x007DF4A0 ECBase::ECHashMap<ECBase::ECString,Multithreading::SynchSafePointer<Animation::AnimationTree> >::ECHashMap

// FUNCTION: 0x007DF530 ECBase::ECHashMap<ECBase::ECString,Multithreading::SynchSafePointer<Animation::AnimationTree> >::~ECHashMap

// FUNCTION: 0x007DF5D0 Map<EC::Cutscene::Actor *,Core::ListQueue<EC::Cutscene::Actor *> >::Map

// FUNCTION: 0x007E04E0
EC::Cutscene::Actor::~Actor()
{
    ECBase::ECDynArray<unsigned int> crust(crustActorIds);
    for (unsigned int i = 0; i < crust.size(); ++i)
    {
        DetachCrust(GetActorIdOf(this), CrustAt(crust, i));
    }
    if (crustApplied != 0 && crustTarget != -1)
    {
        DetachCrust(crustTarget, GetActorIdOf(this));
    }
    if (usesPose != false)
    {
        RemoveAnimation(&treeName, &poseClip);
    }
    actions.DeleteAllVirtual(0);
    LookAt *p = lookAt;
    if (p != 0)
    {
        delete p;
        lookAt = 0;
    }
    if (model != 0 && modelNotOwned == false)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        CCCreature *mapped = GetMappedCreature();
        if (mapped != 0)
        {
            if (modelNotOwned == false)
            {
                mapped->ResetVisualState();
                delete mapped;
                mapped = 0;
            }
            else
            {
                mapped->GetAnimation()->RemoveTree(&player->blendtree, 5);
            }
            if (appearanceType == 1000)
            {
                AnimBase *animation = mapped->GetAnimation();
                animation->weightRequests.SetRequest(1, 1, 0.0f, -1.0f);
            }
        }
    }
    AnimBase *ent = GetEntity();
    if (ent != 0 && modelNotOwned == false && assembledEntity != 0)
    {
        assembledEntity->RemoveFromScene();
        assembledEntity->Unload();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    if (player->cameraActor == this)
    {
        player->cameraActor = 0;
    }
    CutscenePlayer::BindRecord *br = bindRecord;
    if (br != 0)
    {
        delete br;
        bindRecord = 0;
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionSound::vf18()
{
    return 1;
}

// the exe folds these trivial Action virtuals with Stub::NoOp / NoOp_4 / NoOp_8 / ReturnFalse
void EC::Cutscene::Actor::Action::Update(float, float)
{
}

void EC::Cutscene::Actor::Action::Reset()
{
}

void EC::Cutscene::Actor::Action::Stop()
{
}

void EC::Cutscene::Actor::Action::SetPaused(bool)
{
}

void EC::Cutscene::Actor::Action::CollectDependencies(Core::ListQueue<Actor *> &)
{
}

bool EC::Cutscene::Actor::Action::vf18()
{
    return false;
}

bool EC::Cutscene::Actor::Action::WantsSubsteps()
{
    return false;
}

void EC::Cutscene::Actor::Action::OnBind()
{
}

// FUNCTION: 0x007E0890 std::map<ECBase::ECString,EC::Cutscene::Actor::FollowerAniHackEntry>::operator[]

// FUNCTION: 0x007E0DD0
template <> inline FollowerMap::WStringMap(FollowerEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x007E0E90
template <> inline FollowerMap::~WStringMap()
{
}

// FUNCTION: 0x007E0F20 std::map<EC::Cutscene::Actor *,Core::ListQueue<EC::Cutscene::Actor *> >::operator[]

// FUNCTION: 0x007E1000 std::vector<CutscenePlayer::BindRecord>::push_back

// FUNCTION: 0x007E10A0
CutscenePlayer::~CutscenePlayer()
{
    state = 7;
    unsigned int i = 0;
    while (i < actors.size())
    {
        actors[i]->Reset();
        ++i;
    }
    for (i = 0; i < actors.size(); ++i)
    {
        if (actors[i])
        {
            delete actors[i];
            actors[i] = 0;
        }
    }
    lodCurves.DeleteAll(false);
    unsigned int count = soundProjects.size();
    for (i = 0; i < count; ++i)
        SoundManager::Get()->UnloadProject(&soundProjects[i], 0);
    if (g_clientExoApp)
    {
        for (i = 0; i < bindRecords.size(); ++i)
        {
            BindRecord &record = bindRecords[i];
            CCObject *object = g_clientExoApp->GetObjectById(record.objectId);
            if (object)
            {
                object->notHeldByCutscene = true;
                CCCreature *creature = object->GetCreature();
                CCPlaceable *placeable = object->AsPlaceable();
                if (creature || placeable)
                {
                    if (savedScene)
                    {
                        object->ResetVisualState();
                        object->AddToScene(savedScene);
                    }
                    if (!record.putBack && !placeable)
                    {
                        Math::Vector4f position;
                        position.v = object->position.v;
                        Math::Vector4f facing;
                        facing.v = object->orientation.v;
                        Math::Vector4f oldPosition;
                        oldPosition.CopyXYZ(&record.position.x);
                        if (Vector3::Equals(&position, &oldPosition))
                        {
                            Math::Vector4f oldFacing;
                            oldFacing.CopyXYZ(&record.facing.x);
                            if (Vector3::Equals(&facing, &oldFacing))
                            {
                                Math::Vector4f finalPos;
                                finalPos.CopyXYZ(&record.finalPos.x);
                                Math::Vector4f rotated;
                                position.v =
                                    _mm_add_ps(stagePosition.v,
                                               Quaternion::RotateVector(&rotated, &stageOrientation, &finalPos)->v);
                                Quaternion orientation;
                                Quaternion::Multiply(&orientation, stageOrientation, record.finalOri);
                                Math::Vector4f forward;
                                forward.x = 0.0f;
                                forward.y = 1.0f;
                                forward.z = 0.0f;
                                Math::Vector4f turned;
                                facing.v = Quaternion::RotateVector(&turned, &orientation, &forward)->v;
                                facing.z = 0.0f;
                                Math::Vector4f normalized;
                                facing.v = Vector3::Normalized(&normalized, &facing)->v;
                                object->SetPosition(&position, true);
                                object->SetOrientation(&facing);
                                if (creature && creature->Area())
                                {
                                    CCArea *creatureArea = creature->Area();
                                    creature->ReattachAreasOfEffect(&position, creatureArea->CGameObject_data.Get());
                                }
                                goto restored;
                            }
                        }
                        object->SetPosition(&position, true);
                    }
                    else
                    {
                        Math::Vector4f restorePosition;
                        restorePosition.CopyXYZ(&record.position.x);
                        object->SetPosition(&restorePosition, true);
                        Math::Vector4f restoreFacing;
                        restoreFacing.CopyXYZ(&record.facing.x);
                        object->SetOrientation(&restoreFacing);
                    }
                restored:
                    object->SetModelRoom();
                    if (placeable)
                    {
                        Math::Vector4f placePosition;
                        placePosition.CopyXYZ(&record.position.x);
                        placeable->CCObject::GetCurrentModel()->SetPlaceXYZ(&placePosition.x);
                        Math::Vector4f pitchFacing;
                        pitchFacing.CopyXYZ(&record.facing.x);
                        Math::Vector4f yawFacing;
                        yawFacing.CopyXYZ(&record.facing.x);
                        placeable->CCObject::GetCurrentModel()->SetOrientation(&Quaternion::FromYawPitchRoll(
                            Vector3::ToAngle(yawFacing), Vector3::Elevation(&pitchFacing), 0.0f));
                        placeable->CCObject::GetCurrentModel()->AsAnimatable()->RemoveAllAnimationTrees();
                        for (std::vector<ECBase::ECString>::iterator it = record.animationTreeNames.begin();
                             it != record.animationTreeNames.end(); ++it)
                        {
                            Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                            Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
                                manager->GetTree(*it + L".anb");
                            if (tree.target)
                                placeable->CCObject::GetCurrentModel()->AsAnimatable()->AddAnimationTree(tree);
                        }
                    }
                    UnbindObject(object);
                }
            }
        }
    }
    if (savedScene)
    {
        GetEclipseGame()->SetCurrentScene(savedScene);
        savedScene = 0;
    }
    if (scene)
    {
        Renderer::LightManagerDefault *manager = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
        manager->useLightSubsets = true;
        manager->MarkLayoutChanged();
    }
    if (ownsScene)
    {
        GetEclipseGame()->DestroyScene(scene);
        scene = 0;
    }
    if (area)
    {
        area->ResumeAfterCutscene();
        EC::ChunkManager *manager = area->chunkManager_658;
        if (manager)
        {
            manager->useViewers = true;
            manager->f580 = false;
        }
    }
    if (g_clientExoApp)
        g_clientExoApp->guiSystem->CloseScene(0x21);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = true;
    g_shadowRangeOverrideSq = savedShadowRangeSq;
    g_graphics->ClearCutsceneRunning();
}

static inline void AppendFollowerAnimation(FollowerMap &entries, const ECBase::ECString &key,
                                           const ECBase::ECString &name, bool wildcard)
{
    if (wildcard)
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list1;
        list.push_back(name);
    }
    else
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list0;
        list.push_back(name);
    }
}

// FUNCTION: 0x007E2210
bool EC::Cutscene::Actor::FindFollowerAniHackEntry(FollowerAniHackEntry **outEntry)
{
    static unsigned char s_loaded;

    if (!s_loaded)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x121);
        if (table != 0)
        {
            int colTag = table->FindColumn(0x88578372);
            int colTable = table->FindColumn(0x30420c44);
            int colAni = table->FindColumn(0x60b54bc5);
            int row = 0;
            if (0 < table->vf14())
            {
                do
                {
                    ECBase::ECString keyA, tableName, value;
                    if (table->GetStringByIndices(row, colTag, &keyA) &&
                        table->GetStringByIndices(row, colTable, &tableName) &&
                        table->GetStringByIndices(row, colAni, &value))
                    {
                        s_followerAniHackEntries.map[keyA].name = value;
                        GdaStore *store = g_rules->gdaStore;
                        C2DASource *sub = store->FindTableByName(tableName);
                        if (sub != 0)
                        {
                            int colName = sub->FindColumn(0x43c8d895);
                            int j = 0;
                            if (0 < sub->vf14())
                            {
                                do
                                {
                                    ECBase::ECString cell;
                                    if (sub->GetStringByIndices(j, colName, &cell) && cell.size() != 0)
                                    {
                                        if (TagCharAt(cell, cell.size() - 1) == L'*')
                                        {
                                            AppendFollowerAnimation(
                                                s_followerAniHackEntries, keyA,
                                                cell.ToLowerAscii().CheckedSubstring(0, cell.size() - 1), true);
                                        }
                                        else
                                        {
                                            AppendFollowerAnimation(s_followerAniHackEntries, keyA,
                                                                    cell.ToLowerAscii() + L".ani", false);
                                        }
                                    }
                                } while (++j < sub->vf14());
                            }
                        }
                    }
                } while (++row < table->vf14());
            }
        }
        s_loaded = 1;
    }

    CCCreature *creature = GetMappedCreature();
    if (creature)
    {
        FollowerMap::FindResult entry;
        entry = s_followerAniHackEntries.Find(creature->tagText.ToLowerAscii());
        if (entry.found)
        {
            *outEntry = &entry.it->second;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007E2660 ECBase::ECDynArray<CutscenePlayer::BindRecord>::ECDynArray

// FUNCTION: 0x007E26E0
CutscenePlayer::CutscenePlayer(const ECBase::ECString &resourceName)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation(InitializePosition(viewPosition), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation(InitializePosition(stagePosition), 0, 0, 1), stageResource(), stage(0, 0), endScript(),
      speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false), yieldWhileBinding(true),
      seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true), periodicRealignment(false),
      animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((unsigned int)InitializePosition(conversationTurnOffset)), soundProjects(), jumpTarget(0.0f),
      skipped(false), preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri(InitializePosition(lodOriginPos), 0, 0, 1), henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (GetEclipseGame() != 0)
    {
        if (GetEclipseGame()->captureFrameRate != 0.0f)
        {
            fps = GetEclipseGame()->captureFrameRate;
        }
    }
    name = resourceName;
    cutsceneResource = Resources::Find(resourceName, DAT_00AF046C);
    if (!cutsceneResource.resource)
    {
        state = 6;
        return;
    }
    unsigned int size = cutsceneResource.Size();
    Gff4::ImageView image(cutsceneResource.Data(), size);
    if (!image.IsValid())
    {
        state = 6;
        return;
    }
    Gff4::StructReader reader;
    image.GetRootStructReader(&reader);
    Load(&reader, true);
}

inline void ZeroPosition(Math::Vector4f &v)
{
    v.x = 0;
    v.y = 0;
    v.z = 0;
}

// FUNCTION: 0x007E2A70
CutscenePlayer::CutscenePlayer(Gff4::StructReader *gff4Struct, const ECBase::ECString &name)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation((ZeroPosition(viewPosition), 0), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation((ZeroPosition(stagePosition), 0), 0, 0, 1), stageResource(), stage(0, 0), endScript(),
      speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false), yieldWhileBinding(true),
      seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true), periodicRealignment(false),
      animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((ZeroPosition(conversationTurnOffset), 0)), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(), lodOriginOri((ZeroPosition(lodOriginPos), 0), 0, 0, 1),
      henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (GetEclipseGame() != 0)
    {
        if (GetEclipseGame()->captureFrameRate != 0.0f)
        {
            fps = GetEclipseGame()->captureFrameRate;
        }
    }
    this->name = name;
    Load(gff4Struct, true);
}

typedef Core::ListQueue<EC::Cutscene::Actor *> ActorDependencyList;

typedef Map<EC::Cutscene::Actor *, ActorDependencyList> ActorDependencyMap;

static inline ActorDependencyList &ActorDependencies(ActorDependencyMap &dependencies, ActorDependencyMap::Iterator it)
{
    return it.valid ? it.it->second : dependencies.defaultValue;
}

// FUNCTION: 0x007E2D70
void CutscenePlayer::SortActors()
{
    unsigned int output;
    ActorDependencyMap dependencies((ActorDependencyList(0)));
    unsigned int i;
    for (i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *actor = actors[i];
        actor->CollectDependencies(dependencies.entries[actor]);
    }

    output = 0;
    while (!dependencies.entries.empty())
    {
        ActorDependencyMap::Iterator it = dependencies.Begin();
        EC::Cutscene::Actor *selected;
        EC::Cutscene::Actor *key;
        for (;;)
        {
            if (ActorDependencies(dependencies, it).empty())
            {
                selected = dependencies.Key(it);
                key = selected;
                break;
            }
            dependencies.Next(it);
            if (!it.valid)
                goto fallback;
        }
        if (!selected)
        {
        fallback:
            if (dependencies.entries.empty())
                it.valid = false;
            else
            {
                it.it = dependencies.entries.begin();
                it.valid = true;
            }
            selected = dependencies.Key(it);
            key = selected;
        }
        actors[output++] = selected;
        if (it.valid)
            dependencies.entries.erase(it.it);
        for (dependencies.Begin(it); it.valid; dependencies.Next(it))
            ActorDependencies(dependencies, it).ListRemoveValue(&key);
    }

    for (i = 0; i < actors.size(); ++i)
        if (actors[i]->master)
        {
            EC::Cutscene::Actor *actor = actors[i];
            actors.RemoveAt(i);
            actors.InsertAt(actor, 0);
            break;
        }
}

// FUNCTION: 0x007E30B0
bool CutscenePlayer::BindObjectToActor(int actorId, CCObject *object, bool putBack)
{
    CutscenePlayer *self = this;
    if (object != 0)
    {
        object->ResetFade();
    }
    EC::Cutscene::Actor *actor = self->FindActorById(actorId);
    if (actor != 0)
    {
        CCObject *obj = object;
        if (obj)
        {
            obj->notHeldByCutscene = 0;
            CCCreature *creature = obj->GetCreature();
            CCPlaceable *placeable = obj->AsPlaceable();
            if (creature == 0 && placeable == 0)
                goto null_object;
            actor->bindRecord = new BindRecord();
            if (actor->bindRecord != 0)
            {
                if (creature != 0)
                {
                    actor->SetMappedObject(creature->CGameObject_data.Get());
                    if (henchmanTag.size() != 0 && henchmanActor == 0)
                    {
                        if (creature->tagText == henchmanTag)
                        {
                            henchmanActor = actor;
                            ApplyHenchmanActions();
                        }
                    }
                }
                else
                {
                    actor->boundPlaceableId = placeable->CGameObject_data.Get();
                    if (obj->CCObject::GetCurrentModel() != 0)
                    {
                        Graphics::IRenderable *renderable = obj->CCObject::GetCurrentModel()->AsRenderable();
                        static_cast<GraphicsStructures::Object *>(renderable->GetAnimatable())
                            ->AppendEntryNames(&actor->bindRecord->animationTreeNames);
                        actor->SetModel(obj->CCObject::GetCurrentModel(), true);
                    }
                }
                actor->bindRecord->objectId = obj->CGameObject_data.Get();
                CopyPosition(actor->bindRecord->position, obj->position);
                CopyPosition(actor->bindRecord->facing, obj->orientation);
                actor->bindRecord->putBack = putBack;
                CopyPosition(actor->bindRecord->finalPos, actor->finalPos);
                actor->bindRecord->finalOri = actor->finalOri;
                bindRecords.push_back(*actor->bindRecord);
                return true;
            }
            return false;
        }
    null_object:
        actor->modelResRef.Assign(L"tools_null");
        return true;
    }
    return false;
}

// FUNCTION: 0x007E3330
bool CutscenePlayer::BindObjectIdToActor(int actorId, int objectId, bool putBack)
{
    if (g_clientExoApp != 0 && objectId != -1)
    {
        CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
        if (obj != 0)
        {
            CCObject *object = obj->AsObject();
            if (object != 0)
            {
                return BindObjectToActor(actorId, object, putBack);
            }
        }
        return false;
    }
    return BindObjectToActor(actorId, 0, false);
}

// FUNCTION: 0x007E3390
bool CutscenePlayer::BindObjectIdToActorByTag(const ECBase::ECString &tag, int objectId, bool putBack)
{
    EC::Cutscene::Actor *actor = FindActorByTag(tag);
    if (actor != 0)
    {
        return BindObjectIdToActor(actor->actorId, objectId, putBack);
    }
    return false;
}

// FUNCTION: 0x007E33C0
void EC::Cutscene::Actor::ApplyFollowerAniHack()
{
    FollowerAniHackEntry *result = 0;
    if (FindFollowerAniHackEntry(&result))
    {
        followerEntryFound = true;
    }
    else
    {
        if (!usesPose || !poseHumanoid || appearanceType == 0xffff)
            return;
        unsigned char rule;
        g_rules->GetBool(2, appearanceType, 0x469e64c4, &rule);
        if (rule)
            return;
    }

    followerRuleApplied = true;
    const int count = actions.InlineSize();
    FollowerAniHackEntry *entry = result;
    for (int i = count - 1; i >= 0; --i)
    {
        if (actions[i]->type != 4)
            continue;
        ActionPlayAnimation *anim = static_cast<ActionPlayAnimation *>(actions[i]);
        if (entry)
        {
            if (entry->list0.Contains(anim->name44))
                continue;
            for (unsigned k = 0; k < entry->list1.size(); ++k)
            {
                const ECBase::ECString &prefix = entry->list1[k];
                if (anim->name44.size() >= prefix.size() &&
                    anim->name44.CheckedSubstring(0, prefix.size()).EqualsNoCase(prefix))
                {
                    goto keepAction;
                }
            }
        }
        actions.RemoveAt(i);
    keepAction:;
    }

    pose = -1;
    previousPose = -1;
    treeName.Assign(L"");
    poseClip = !entry ? ECBase::ECString(L"pause") : entry->name;
    previousPoseClip.Assign(L"");
    transitionClip.Assign(L"");
    transitionLength = 0.0f;
    poseSpeed = 1.0f;
    transitionDelay = 0.0f;
}

// FUNCTION: 0x007E36B0
bool EC::Cutscene::Actor::Bind()
{
    if (bound)
        return false;
    if (!model)
    {
        if (mappedCreatureId == ~0u && !assembledEntity && mappingTag.size())
        {
            int id;
            unsigned resolvedId;
            ECBase::ECString *tag = &mappingTag;
            if (!tag->StartsWith(L"HENCHMAN", 8))
            {
                resolvedId = player->ResolveTag(tag, 0);
                id = resolvedId;
            }
            else
            {
                do
                {
                    ++player->henchmanCounter;
                    resolvedId = player->ResolveTag(tag, player->henchmanCounter);
                    id = resolvedId;
                    if (resolvedId == ~0u)
                        goto create_model;
                } while (player->usedObjectIds.VectorContains(id));
            }
            if (resolvedId != ~0u && g_clientExoApp && !player->usedObjectIds.VectorContains(id))
            {
                CCObject *object = g_clientExoApp->GetObjectById(resolvedId);
                if (object)
                {
                    bool putBack;
                    if (!player->conversation ||
                        (player->stageAtCurrentLocation && PartyLeaderId() == object->CGameObject_data.Get()))
                        putBack = true;
                    else
                        putBack = false;
                    player->BindObjectToActor(actorId, object, putBack);
                    ECBase::ECDynArray<int> *used = &player->usedObjectIds;
                    used->push_back(id);
                }
            }
        }
    create_model:
        if (!model && mappedCreatureId == ~0u && !assembledEntity)
        {
            if (modelResRef.size())
            {
                if (crustTarget == -1)
                {
                    model = g_graphics->CreateModelNode(modelResRef, modelResRef, -1, -1, 0);
                }
                else
                {
                    Actor *target = player->FindActorById(crustTarget);
                    if (target)
                    {
                        Graphics::IBaseObject *handle = target->GetModelHandle();
                        model = g_graphics->CreateModelNodeFromFile(&modelResRef, &modelResRef, handle, -1, -1, 0);
                    }
                }
            }
            else if (creatureResRef.size())
            {
                CAppearance *app = &appearance;
                CAppearance::LoadFromCreatureTemplate(app, &creatureResRef);
                ClearUnmaskedSlots(app);
                assembledEntity = AnimBase::Create(app->GetModelKind(0));
                if (assembledEntity)
                {
                    assembledEntity->LodLevelFromBand(0, 0);
                    unsigned objectId = mappedCreatureId;
                    BuildAppearanceModel(app, assembledEntity, false, objectId);
                    unsigned char slot = 3;
                    do
                    {
                        EquipWeaponModel(slot, app, static_cast<AnimBaseWield *>(assembledEntity), ~0u);
                        ++slot;
                    } while (slot < 5);
                    unsigned type = appearance.appearanceType;
                    appearanceType = (unsigned short)type;
                    AddOverlayTree();
                }
            }
        }
    }
    AnimBase *entity = GetEntity();
    if (entity)
        ForceModelLevel(entity);
    if (g_clientExoApp && bindRecord)
    {
        CCObject *object;
        if (mappedCreatureId != ~0u)
            object = g_clientExoApp->GetObjectById(mappedCreatureId);
        else
            object = g_clientExoApp->GetObjectById(bindRecord->objectId);
        if (object)
            player->BindObject(object);
    }
    if (model || mappedCreatureId != ~0u || assembledEntity)
        AddAnimationTree(&player->blendtree);
    for (unsigned i = 0; i < actions.size(); ++i)
        actions[i]->OnBind();
    if (g_clientExoApp && player->scene && (!bindRecord || player->ownsScene == 1))
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            creature->ResetVisualState();
            Graphics::ISceneInstance *scene = player->scene;
            creature->AddToScene(scene);
        }
        else if (model)
        {
            Graphics::ISceneInstance *scene = player->scene;
            scene->AddObject(model, true);
        }
        else if (assembledEntity)
        {
            Graphics::ISceneInstance *scene = player->scene;
            assembledEntity->AddToScene(scene);
        }
    }
    if (GetModelHandle())
    {
        GetModelHandle()->PresimulateEmitters();
        if (modelScale != 1.0f)
            GetModelHandle()->SetUniformScale(modelScale);
    }
    ECBase::ECDynArray<GraphicsStructures::ILight *> *components = GetModelComponents();
    if (components)
    {
        unsigned count = components->size();
        for (unsigned i = 0; i < count; ++i)
        {
            (*components)[i]->MarkPriority();
        }
    }
    clipRecords.ReserveIfAboveSize(playAnimationCount);
    if (mappedCreatureId != ~0u && g_clientExoApp)
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            __declspec(align(16)) CAppearance app;
            CAppearance *snapshot = creature->appearanceSnapshot;
            app.CopyFrom(snapshot);
            ClearUnmaskedSlots(&app);
            CAppearance *current = creature->appearance;
            if (app.IsDifferentFrom(current))
            {
                creature->SetAppearance(&app, false, false, false);
            }
            CAppearance *applied = creature->appearance;
            unsigned activeType = applied->appearanceType;
            appearanceType = (unsigned short)activeType;
            creature->GetAnimation()->SetBlendTreePriority(&player->blendtreeName, 0);
            if (appearanceType == 1000)
            {
                AnimBase *animation = creature->GetAnimation();
                float weight = CRules::GetGlobalFloat(0x17, 0x3fc13de1, 0.30000001192092896f);
                animation->weightRequests.SetRequest(1, 1, weight, -1.0f);
            }
        }
    }
    ApplyFollowerAniHack();
    UpdatePoseTransition();
    bound = true;
    return true;
}

unsigned char g_areaChunkQueueEmpty = 1;

// FUNCTION: 0x007E3D30
bool CutscenePlayer::Update(float dt)
{
    bool playAll = true;
    unsigned char flag = 0;
    if (GetEclipseGame())
        flag = GetEclipseGame()->f259;
    if (!cameraActor && g_clientExoApp)
    {
        CameraRig *camera = g_clientExoApp->GetCamera();
        if (camera)
            SoundManager::Get()->SetListenerPosition(&camera->finalPosition, 0);
    }
    switch (state)
    {
    case 0:
        if (!AreResourcesLoaded())
            break;
        MoveHenchmanActorsToEnd();
        MoveCrustActorsToEnd();
        state = 1;
    case 1: {
        if (area && area->chunkManager_658)
        {
            area->chunkManager_658->useViewers = false;
            AreaChunkManager(area)->f580 = true;
        }
        for (unsigned int i = 0; i < actors.size(); ++i)
        {
            if (!actors[i]->bindRecord && actors[i]->Bind() && yieldWhileBinding && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->ShowScene(0x21);
                }
                return true;
            }
        }
        UpdateLodPositions(0.0f);
        EC::ChunkManager *chunks = 0;
        if (area && (chunks = area->chunkManager_658) != 0)
            chunks->Update();
        g_lodManager.Update(1000.0f);
        int count = 0;
        for (;;)
        {
            char lodPending = g_lodManager.updatePending;
            bool roomPending = chunks && chunks->CountPendingRooms() != 0;
            if (!lodPending && !roomPending)
                break;
            if (roomPending)
                chunks->Update();
            if (lodPending)
                g_lodManager.Update(1000.0f);
            if ((yieldWhileBinding || count > 10000) && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->ShowScene(0x21);
                }
                return true;
            }
            ++count;
        }
        SortActors();
        state = 2;
    }
    case 2:
        if ((flags & 2) && g_areaChunkQueueEmpty)
        {
            if (area)
                area->SuspendForCutscene(true);
            g_graphics->SetCutsceneRunning();
            if (scene && scene->umbraScene)
                scene->umbraScene->BuildSceneDatabase();
            if (flags & 4)
                state = 5;
            else
            {
                g_clientExoApp->projectileManager->ClearProjectiles();
                for (unsigned int i = 0; i < bindRecords.size(); ++i)
                {
                    BindRecord &record = (i < bindRecords.size()) ? bindRecords.RawFirst()[i]
                                                                  : ECBase::ECDynArray<BindRecord>::s_default;
                    CCObject *object = g_clientExoApp->GetObjectById(record.objectId);
                    if (object)
                        object->SetShownInRoom(true);
                }
                for (unsigned int i = 0; i < actors.size(); ++i)
                {
                    if (actors[i]->bindRecord)
                    {
                        actors[i]->Bind();
                        if (!conversation)
                        {
                            unsigned int id = actors[i]->boundPlaceableId;
                            if (id != ~0u)
                            {
                                CCObject *object = g_clientExoApp->GetObjectById(id);
                                if (object)
                                    object->AIUpdate(0.0f);
                            }
                        }
                    }
                }
                if (conversation)
                    conversation->RemoveMarkedParticipants();
                if (cameraActor)
                {
                    Quaternion orientation;
                    SetView(&cameraActor->GetPosition(), cameraActor->GetOrientation(&orientation), cameraActor->fov);
                }
                state = 3;
                if (ownsScene && scene && g_graphics->GetCurrentScene() != scene)
                {
                    savedScene = g_graphics->GetCurrentScene();
                    GetEclipseGame()->SetCurrentScene(scene);
                }
                if (!animatic.empty() && GetEclipseGame() && !flag)
                {
                    state = 7;
                    static_cast<GameModeMovie *>(g_clientExoApp->GetGameModeController()->modes[10])
                        ->PlayMovie(animatic + L".bik");
                }
            }
        }
        if (scene)
        {
            Renderer::LightManagerDefault *lights = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
            lights->useLightSubsets = lightOcclusion;
            lights->MarkLayoutChanged();
        }
        if (state != 3)
            break;
    case 3:
        if (g_areaChunkQueueEmpty)
        {
            switch (warmUp)
            {
            case 0:
                warmUp = 1;
                dt = 0.0f;
                if (g_clientExoApp)
                    g_clientExoApp->guiSystem->CloseScene(0x21);
                playAll = false;
                break;
            case 1:
                warmUp = 2;
                dt = 0.0f;
            case 2: {
                accumulator += dt;
                if (accumulator < jumpTarget)
                {
                    accumulator = jumpTarget;
                    for (unsigned int i = 0; i < actors.size(); ++i)
                        actors[i]->StopActions();
                    speakingLines = 0;
                    playAll = false;
                }
                jumpTarget = 0.0f;
                int frame = static_cast<int>(accumulator * fps + 0.5);
                if (!ended && frame >= lastFrame)
                {
                    frame = lastFrame;
                    ended = true;
                }
                float time = frame / fps;
                dt = time - clock;
                clock = time;
                break;
            }
            }
            Step(dt, playAll);
            if (ended && !holdAtEnd)
                Skip();
        }
        if (area)
            area->UpdateLayout();
        if (state == 7)
        {
            if (g_clientExoApp)
                g_clientExoApp->guiSystem->CloseScene(0x21);
            return false;
        }
        break;
    case 5: {
        accumulator = dt;
        float oldTime = clock;
        clock = static_cast<int>(accumulator * fps + 0.5) / fps;
        if (seekMode || clock < oldTime)
        {
            oldTime = 0.0f;
            for (unsigned int i = 0; i < actors.size(); ++i)
            {
                actors[i]->StopActions();
                actors[i]->Reset();
            }
        }
        Step(clock - oldTime, true);
        break;
    }
    case 6:
    case 7:
        if (g_clientExoApp)
            g_clientExoApp->guiSystem->CloseScene(0x21);
        return false;
    }
    if ((unsigned int)state <= 2 && showLoadingScene && g_clientExoApp)
        g_clientExoApp->guiSystem->ShowScene(0x21);
    return true;
}

// Folded by /OPT:ICF with std::pair<ECBase::ECString, ECBase::ECString>::pair (0x005B6E30).
EC::Cutscene::Actor::ClipRecord::ClipRecord()
{
}
