#include "Renderer/LightManagerDefault.h"
#include "SmartData/Attribute.h"
#include "CProjectileManager.h"
#include "Stub.h"
#include "CutscenePlayer.h"
#include <vector>
#include <algorithm>
#include <functional>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_WriteBarrier)
#include "Core/Vector.h"
#include "Core/ListQueue.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/Action.h"
#include "EC/Cutscene/Curve.h"
#include "EC/ChunkManager.h"
#include "Gff4/GenericRef.h"
#include "Conversation.h"
#include "Resources.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "Stage.h"
#include "Quaternion.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "GraphicsStructures/Object.h"
#include "EclipseGame.h"
#include "LodManager.h"
#include "IAreaLayout.h"
#include "IGUISystem.h"
#include "CCPlaceable.h"
#include "Animation/AnimationManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "GameModeController.h"
#include "GameModeMovie.h"

namespace EC
{
namespace Cutscene
{
template <class T> T *__fastcall VectorBackOrDefault(std::vector<T> *times);
}
} // namespace EC

template __declspec(noinline) bool std::vector<float>::empty() const;

extern "C" void __cdecl _invalid_parameter_noinfo();
extern Eclipse::IGraphicsInternal *g_graphics;
extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x00691CF0
ECBase::ECString CutscenePlayer::GetEndScript()
{
    return endScript;
}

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
void CutscenePlayer::SetView(void *position, void *orientation, float fov)
{
    *(__m128 *)&viewPosition = *(__m128 *)position;
    float *o = (float *)orientation;
    viewOrientation.x = o[0];
    viewOrientation.y = o[1];
    viewOrientation.z = o[2];
    viewOrientation.w = o[3];
    viewFov = fov;
}

// FUNCTION: 0x007CD0A0
unsigned int CutscenePlayer::ResolveTag(void *tag, int n)
{
    int local;
    *((unsigned char *)&local + 3) = 0;
    return Conversation::ResolveObjectTag(static_cast<ECBase::ECString *>(tag), ownerId, 0, n,
                                          (unsigned char *)&local + 3);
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
void *CutscenePlayer::FindConversationParticipant(unsigned int id)
{
    if (conversation != 0)
    {
        return conversation->FindParticipant(id);
    }
    return 0;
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

// FUNCTION: 0x007CDC40
void CutscenePlayer::SetStage(void *position, void *orientation)
{
    if (stageResRef.size() != 0)
    {
        *(__m128 *)&stagePosition = *(__m128 *)position;
        float *o = (float *)orientation;
        stageOrientation.x = o[0];
        stageOrientation.y = o[1];
        stageOrientation.z = o[2];
        stageOrientation.w = o[3];
    }
}

// FUNCTION: 0x007CDC90
void CutscenePlayer::GetCameraView(void *outPosition, void *outOrientation, float *outFov)
{
    *(__m128 *)outPosition = *(__m128 *)&viewPosition;
    float *o = (float *)outOrientation;
    o[0] = viewOrientation.x;
    o[1] = viewOrientation.y;
    o[2] = viewOrientation.z;
    o[3] = viewOrientation.w;
    Graphics::ICamera *cfg =
        reinterpret_cast<Graphics::ICamera *>(reinterpret_cast<Stub *>(g_graphics->GetCurrentScene())->GetDword_0xC0());
    double fov = viewFov;
    *outFov = (float)(fov / cfg->GetAspectRatio());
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
void CutscenePlayer::UnbindObject(void *obj)
{
    Conversation *conv = conversation;
    if (conv != 0)
    {
        unsigned int objectId =
            ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification> *)((char *)obj + 4))
                ->Get();
        conv->MarkParticipantForRemoval(objectId);
        return;
    }
    Conversation::ReleaseObjectFromScene(static_cast<CCObject *>(obj));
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
                if (action->type == 0x19 && ((ECBase::ECString *)(action + 1))->operator==(tag) &&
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
        const BindRecord *record = (const BindRecord *)bindRecords.GetOrDefault(i);
        if (record->objectId == objectId)
            return true;
    }
    return false;
}

// FUNCTION: 0x007D2AA0
bool CutscenePlayer::SetStageByTag(const ECBase::ECString &tag)
{
    if (g_clientExoApp != 0 && !stageResRef.empty() && tag.size() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        unsigned int leaderId = party->leader.Get();
        CCCreature *__restrict creature = g_clientExoApp->GetCreatureById(leaderId);
        CCArea *area = creature->Area();
        __declspec(align(16)) struct
        {
            Vector3 up;
            float upW;
            float pad0, pad1, pad2;
            float angle;
            float x, y, z, w;
        } facing;
        Vector3 &up = facing.up;
        Vector3 &dir = *(Vector3 *)&facing.x;
        __declspec(align(16)) struct
        {
            Vector3 pos;
            float posW;
            Quaternion q;
        } placement;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        if (stageAtCurrentLocation)
        {
            CCCreature *__restrict spk = g_clientExoApp->GetCreatureById(stageSpeakerId);
            if (spk == 0)
                return false;
            *(__m128 *)&placement.pos = *(__m128 *)&spk->position;
            *(__m128 *)&up = _mm_sub_ps(*(__m128 *)&creature->position, *(__m128 *)&placement.pos);
            *(__m128 *)&dir = *(__m128 *)Vector3::Normalized((Vector3 *)&placement.q, &up);
        }
        else
        {
            char *entry = (char *)area->FindNearestNamedEntry((void *)&tag, &creature->position.x);
            if (*(int *)(entry + 0x48) == 0)
                return false;

            placement.pos.CopyXYZ(entry);
            __m128 entryPosition = *(__m128 *)&placement.pos;
            _ReadWriteBarrier();
            *(__m128 *)&placement.pos = entryPosition;
            up.CopyXYZ(entry + 0xc);
            *(__m128 *)&dir = *(__m128 *)&up;
        }
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        facing.angle = Vector3::ToAngle(dir);
        facing.angle = facing.angle * 0.017453279346227646;
        Quaternion *orientation = placement.q.FromAxisAngle(&up.x, facing.angle);
        SetStage(&placement.pos, orientation);
        stageResource = Resources::Find(stageResRef, DAT_00AF046C);
        if (stageResource.resource != 0)
        {
            unsigned int sz = stageResource.Size();
            stageData = stageResource.Data();
            stageSize = sz;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x007D2CA0
bool CutscenePlayer::GetStageBounds(void *outMin, void *outMax)
{
    Stage *s = reinterpret_cast<Stage *>(&stageData);
    if (s->data != 0 && s->size > 0x1c && *(int *)s->data == 0x20464647 && ((int *)s->data)[1] == 0x302e3456)
    {
        typedef bool (Stage::*GetBoundsFn)(float *, const Quaternion *, float *, float *);
        union {
            char (Stage::*c)(float *, const Quaternion *, float *, float *);
            GetBoundsFn b;
        } fn;
        fn.c = &Stage::GetBounds;
        return (s->*fn.b)((float *)&stagePosition, &stageOrientation, (float *)outMin, (float *)outMax);
    }
    return false;
}

static __forceinline void Sample(Math::Vector4f &v, EC::Cutscene::Curve *&x, EC::Cutscene::Curve *&y,
                                 EC::Cutscene::Curve *&z, float time)
{
    float a = x->ValueAt(time);
    float b = y->ValueAt(time);
    float c = z->ValueAt(time);
    v.x = a;
    v.y = b;
    v.z = c;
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
    __declspec(align(16)) Math::Vector4f pos;
    Sample(pos, lodCurves[0], lodCurves[1], lodCurves[2], time);
    __declspec(align(16)) Math::Vector4f buf;
    Vector3 *r = Quaternion::RotateVector((Vector3 *)&buf, &lodOriginOri, (Vector3 *)&pos);
    *(__m128 *)&pos = _mm_add_ps(*(__m128 *)&lodOriginPos, *(__m128 *)r);
    r = Quaternion::RotateVector((Vector3 *)&buf, &stageOrientation, (Vector3 *)&pos);
    *(__m128 *)out = _mm_add_ps(*(__m128 *)&stagePosition, *(__m128 *)r);
    return out;
}

// FUNCTION: 0x007D3A10
void CutscenePlayer::UpdateLodPositions(float t)
{
    if (area != 0)
    {
        EC::ChunkManager *cm = area->chunkManager_658;
        if (cm != 0)
        {
            Math::Vector4f p;
            SampleLodPosition((float *)&p, t);
            *(__m128 *)&cm->streamPoint = *(__m128 *)&p;
            double time = t + 1.0;
            if (!(runTime > time))
            {
                time = runTime;
            }
            SampleLodPosition((float *)&p, (float)time);
            *(__m128 *)&cm->field570 = *(__m128 *)&p;
        }
    }
}

// FUNCTION: 0x007D7D50
char CutscenePlayer::AreResourcesLoaded()
{
    unsigned int index = 0;
    while (index < preloads.size())
    {
        if (preloads.GetOrDefault(index)->State() != 2)
        {
            if ((flags & 1) == 0)
            {
                return 0;
            }
            if (!Resources::WaitLoaded(preloads.GetOrDefault(index)))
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
static __forceinline const wchar_t &TagCharAt(const ECBase::ECString &tag, unsigned int i)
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
    if (SoundManager::Get()->LoadProject((void *)&project, false))
    {
        soundProjects.push_back(project);
        return true;
    }
    return false;
}

// FUNCTION: 0x007DA0F0
void CutscenePlayer::CollectStepTimes(float prevTime, std::vector<float> &outTimes)
{
    for (unsigned i = 0; i < actors.size(); ++i)
        actors[i]->CollectStepTimes(clock - prevTime, clock, outTimes);
    std::sort(outTimes.begin(), outTimes.end(), std::less<float>());

    bool append = outTimes.empty();
    if (append)
    {
        if (append)
            outTimes.push_back(clock);
        return;
    }
    append = *EC::Cutscene::VectorBackOrDefault<float>(&outTimes) + 0.0001 < clock;
    if (append)
        outTimes.push_back(clock);
}

// FUNCTION: 0x007DD4C0
void CutscenePlayer::Step(float dt, bool playAll)
{
    typedef void *(EC::Cutscene::Actor::*GetPosFn)(void *);
    union {
        Math::Vector4f (EC::Cutscene::Actor::*v)();
        GetPosFn p;
    } getPos;
    getPos.p = 0;
    {
        Math::Vector4f (EC::Cutscene::Actor::*m)() = &EC::Cutscene::Actor::GetPosition;
        getPos.v = m;
    }

    unsigned int i;
    __declspec(align(16)) struct
    {
        Math::Vector4f start;
        Math::Vector4f current;
    } positions;

    for (i = 0; i < actors.size(); ++i)
    {
        actors[i]->movedThisStep = false;
        EC::Cutscene::Actor **pa = &actors[i];
        EC::Cutscene::Actor **pd = &actors[i];
        float *pos = (float *)((*pa)->*getPos.p)(&positions.current);
        *(__m128 *)&(*pd)->stepStartPosition = *(__m128 *)pos;
    }

    ECBase::ECDynArray<float> times((unsigned int)0);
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
        SetView((cameraActor->*getPos.p)(&positions.start), cameraActor->GetOrientation(&positions.current), fov);
        SoundManager::Get()->SetListenerPosition((float *)(cameraActor->*getPos.p)(&positions.current), 0);
        SoundManager::Get()->SetListenerOrientationFromQuat((float *)cameraActor->GetOrientation(&positions.current));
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
            positions.start.x = a->stepStartPosition.x;
            positions.start.y = a->stepStartPosition.y;
            positions.start.z = a->stepStartPosition.z;
            (actors[i]->*getPos.p)(&positions.current);
            float dx = positions.start.x - positions.current.x;
            float dy = positions.start.y - positions.current.y;
            float dz = positions.start.z - positions.current.z;
            if (fabs(dx) > 0.001f && fabs(dy) > 0.001f && fabs(dz) > 0.001f)
            {
                a->UpdateRoom();
            }
        }
        ++i;
    }
    UpdateLodPositions(clock);
}

// FUNCTION: 0x007DF120
void CutscenePlayer::ApplyHenchmanActions()
{
    if (henchmanActor)
    {
        for (int i = henchmanActor->actions.size() - 1; i > 0; --i)
        {
            if (henchmanActor->actions[i]->type == 4)
                ((ECBase::ECDynArray<unsigned int> *)&henchmanActor->actions)->RemoveAt(i);
        }
        for (unsigned int i = 0; i < henchmanActions.Count(); ++i)
        {
            struct
            {
                Gff4::Block *block;
                unsigned int offset;
                unsigned int a, b;
            } image = {henchmanActions.block, henchmanActions.imageSize, 0, 0};
            _WriteBarrier();
            unsigned int value = henchmanActions.list[i * 2 + 2];
            Gff4::GenericRef ref;
            ref.block = image.block;
            ref.unkC = *(const unsigned short *)&henchmanActions.list[i * 2 + 1];
            ref.imageSize = image.offset;
            ref.a = value;
            unsigned int reader[4];
            ref.GetStructReader(reader);
            if (reader[3])
                henchmanActor->AddAction(reader);
        }
        for (unsigned int j = 0; j < actors.size(); ++j)
        {
            EC::Cutscene::Actor *a = actors[j];
            for (int k = a->actions.size() - 1; k >= 0; --k)
            {
                EC::Cutscene::Actor::Action *local = a->actions[k];
                if (local->type == 0x1c && *reinterpret_cast<unsigned int *>(local + 1) == 0xee6b2800)
                {
                    if (a == henchmanActor)
                    {
                        EC::Cutscene::Actor::Action *removed = local;
                        reinterpret_cast<Core::Vector *>(&a->actions)->VectorRemoveValue<void *>(&removed);
                    }
                    else
                    {
                        *reinterpret_cast<unsigned int *>(local + 1) = henchmanActor->actorId;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007E0D20
void *CutscenePlayer::AddActor(void *gff4Struct)
{
    EC::Cutscene::Actor *actor = 0;
    actor = new EC::Cutscene::Actor(static_cast<Gff4::StructReader *>(gff4Struct), this);
    if (actor->actorId != -1)
    {
        gff4Struct = actor;
        reinterpret_cast<std::vector<void *> *>(&actors)->push_back(gff4Struct);
        return actor;
    }
    gff4Struct = actor;
    delete actor;
    return 0;
}

extern float g_shadowRangeOverrideSq;

// FUNCTION: 0x007E10A0
CutscenePlayer::~CutscenePlayer()
{
    struct __declspec(align(16))
    {
        Math::Vector4f facing, position;
        Vector3 forward;
        int pad0;
        Vector3 oldFacing;
        int pad1;
        Vector3 pitchFacing;
        int pad2;
        Vector3 oldPosition;
        int pad3;
        Vector3 yawFacing;
        int pad4;
        Quaternion orientation;
        Vector3 finalPos;
        int pad5;
        Vector3 placePosition;
        int pad6;
        Math::Vector4f restoreFacing;
        Math::Vector4f restorePosition;
    } vectors;
    struct __declspec(align(16)) VectorResults
    {
        Math::Vector4f rotated;
        Quaternion yaw;
        Math::Vector4f normalized;
        Math::Vector4f facing;
        __forceinline VectorResults()
        {
        }
    };
    const VectorResults &temporaryResults = VectorResults();
    VectorResults &results = const_cast<VectorResults &>(temporaryResults);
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
                        vectors.position.v = object->position.v;
                        vectors.facing.v = object->orientation.v;
                        vectors.oldPosition.CopyXYZ(&record.position);
                        if (Vector3::Equals(reinterpret_cast<const Vector3 *>(&vectors.position), &vectors.oldPosition))
                        {
                            vectors.oldFacing.CopyXYZ(&record.facing);
                            if (Vector3::Equals(reinterpret_cast<const Vector3 *>(&vectors.facing), &vectors.oldFacing))
                            {
                                vectors.finalPos.CopyXYZ(&record.finalPos);
                                vectors.position.v = _mm_add_ps(
                                    stagePosition.v,
                                    Quaternion::RotateVector(&results.rotated, &stageOrientation, &vectors.finalPos)
                                        ->v);
                                Quaternion::Multiply(&vectors.orientation, stageOrientation, record.finalOri);
                                vectors.forward.x = 0.0f;
                                vectors.forward.y = 1.0f;
                                vectors.forward.z = 0.0f;
                                vectors.facing.v =
                                    Quaternion::RotateVector(&results.facing, &vectors.orientation, &vectors.forward)
                                        ->v;
                                vectors.facing.z = 0.0f;
                                vectors.facing.v = Vector3::Normalized(&results.normalized, &vectors.facing)->v;
                                object->SetPosition(&vectors.position, true);
                                object->SetOrientation(&vectors.facing.v);
                                if (creature && creature->Area())
                                {
                                    CCArea *creatureArea = creature->Area();
                                    creature->ReattachAreasOfEffect(&vectors.position,
                                                                    creatureArea->CGameObject_data.Get());
                                }
                                goto restored;
                            }
                        }
                        object->SetPosition(&vectors.position, true);
                    }
                    else
                    {
                        reinterpret_cast<Vector3 &>(vectors.restorePosition).CopyXYZ(&record.position);
                        object->SetPosition(&vectors.restorePosition, true);
                        reinterpret_cast<Vector3 &>(vectors.restoreFacing).CopyXYZ(&record.facing);
                        object->SetOrientation(&vectors.restoreFacing.v);
                    }
                restored:
                    object->SetModelRoom();
                    if (placeable)
                    {
                        vectors.placePosition.CopyXYZ(&record.position);
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->SetPlaceXYZ(&vectors.placePosition.x);
                        vectors.pitchFacing.CopyXYZ(&record.facing);
                        vectors.yawFacing.CopyXYZ(&record.facing);
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->SetOrientation(
                                Quaternion::FromYawPitchRoll(&results.yaw, Vector3::ToAngle(vectors.yawFacing),
                                                             Vector3::Elevation(&vectors.pitchFacing), 0.0f));
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->AsAnimatable()
                            ->RemoveAllAnimationTrees();
                        for (std::vector<ECBase::ECString>::iterator it = record.animationTreeNames.begin();
                             it != record.animationTreeNames.end(); ++it)
                        {
                            Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                            Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
                                manager->GetTree(*it + L".anb");
                            if (tree.target)
                                static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                                    ->AsAnimatable()
                                    ->AddAnimationTree(tree);
                        }
                    }
                    UnbindObject(object);
                }
            }
        }
    }
    if (savedScene)
    {
        EclipseGame::Get()->SetCurrentScene(savedScene);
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
        EclipseGame::Get()->DestroyScene(scene);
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

typedef Core::ListQueue<unsigned int> ActorDependencyList;
typedef Map<unsigned int, ActorDependencyList> ActorDependencyMap;
typedef ActorDependencyMap::Tree::_Mybase ActorDependencyTree;

template __declspec(noinline) ActorDependencyMap::Map(ActorDependencyList);
template __declspec(noinline) ActorDependencyList &ActorDependencyMap::Tree::operator[](const unsigned int &key);
template __declspec(noinline) ActorDependencyTree::iterator ActorDependencyTree::erase(ActorDependencyTree::iterator);

static __forceinline ActorDependencyList &ActorDependencies(ActorDependencyMap &dependencies,
                                                            ActorDependencyMap::Iterator it)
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
        unsigned int key = reinterpret_cast<unsigned int>(actor);
        actor->CollectDependencies(&dependencies.entries[key]);
    }

    output = 0;
    while (!dependencies.entries.empty())
    {
        ActorDependencyMap::Iterator it = dependencies.Begin();
        unsigned int selected;
        unsigned int key;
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
        actors[output++] = reinterpret_cast<EC::Cutscene::Actor *>(selected);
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

static __forceinline void CopyPosition(CutscenePlayer::BindRecord::Float3 &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

template __declspec(noinline) void std::vector<CutscenePlayer::BindRecord>::push_back(
    const CutscenePlayer::BindRecord &);

struct BindRecordStorage
{
    __declspec(align(4)) char bytes[sizeof(CutscenePlayer::BindRecord)];
    __forceinline BindRecordStorage()
    {
        CutscenePlayer::BindRecord *record = reinterpret_cast<CutscenePlayer::BindRecord *>(this);
        record->finalOri.x = 0.0f;
        record->finalOri.y = 0.0f;
        record->finalOri.z = 0.0f;
        record->finalOri.w = 1.0f;
        typedef ECBase::ECDynArray<ECBase::ECString> Names;
        record->animationTreeNames.Names::ECDynArray(0);
    }
};

// FUNCTION: 0x007E30B0
bool CutscenePlayer::BindObjectToActor(volatile int actorId, CCObject *object, bool putBack)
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
            CCCreature *iVar4 = obj->GetCreature();
            (int &)actorId = reinterpret_cast<int>(obj->AsPlaceable());
            if (iVar4 == 0 && (int &)actorId == 0)
                goto null_object;
            actor->bindRecord = reinterpret_cast<BindRecord *>(new BindRecordStorage);
            if (actor->bindRecord != 0)
            {
                if (iVar4 != 0)
                {
                    actor->SetMappedObject(reinterpret_cast<CCObject *>(iVar4)->CGameObject_data.Get());
                    if (henchmanTag.size() != 0 && henchmanActor == 0)
                    {
                        if (reinterpret_cast<CCObject *>(iVar4)->tagText == henchmanTag)
                        {
                            henchmanActor = actor;
                            ApplyHenchmanActions();
                        }
                    }
                }
                else
                {
                    actor->boundPlaceableId = reinterpret_cast<CCObject *>((int &)actorId)->CGameObject_data.Get();
                    if (obj->CCObject::GetCurrentModel() != 0)
                    {
                        Graphics::IRenderable *renderable =
                            static_cast<Graphics::IBaseObject *>(obj->CCObject::GetCurrentModel())->AsRenderable();
                        static_cast<GraphicsStructures::Object *>(renderable->GetAnimatable())
                            ->AppendEntryNames(&actor->bindRecord->animationTreeNames);
                        actor->SetModel(static_cast<Graphics::IBaseObject *>(obj->CCObject::GetCurrentModel()), true);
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
            CCObject *object = reinterpret_cast<CCObject *>(obj->AsObject());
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

extern LodManager g_lodManager;
unsigned char g_areaChunkQueueEmpty = 1;

// the area's chunk manager, read through an inline accessor (Update reloads the
// area for the second store)
static __forceinline EC::ChunkManager *AreaChunkManager(CCArea *area)
{
    return area->chunkManager_658;
}

// FUNCTION: 0x007E3D30
bool CutscenePlayer::Update(float dt)
{
    bool playAll = true;
    unsigned char flag = 0;
    if (EclipseGame::Get())
        flag = EclipseGame::Get()->f259;
    if (!cameraActor && g_clientExoApp)
    {
        void *camera = g_clientExoApp->GetCamera();
        if (camera)
            SoundManager::Get()->SetListenerPosition((float *)((char *)camera + 0x70), 0);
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
                    _ReadWriteBarrier();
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
                    _ReadWriteBarrier();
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
                area->SuspendForCutscene(1);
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
                    CCObject *object = g_clientExoApp->GetObjectById(GetBindRecord(i).objectId);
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
                    EclipseGame::Get()->SetCurrentScene(scene);
                }
                if (!animatic.empty() && EclipseGame::Get() && !flag)
                {
                    state = 7;
                    static_cast<GameModeMovie *>(g_clientExoApp->GetGameModeController()->modes[10])
                        ->PlayMovie(&(animatic + L".bik"));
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
                int frame = (int)(accumulator * fps + 0.5);
                if (!ended && frame >= lastFrame)
                {
                    frame = lastFrame;
                    ended = true;
                }
                float time = (float)frame / fps;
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
        clock = (float)(int)(accumulator * fps + 0.5) / fps;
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
