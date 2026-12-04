// The original translation unit of the object 0x007E0D20..0x007E45E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/LightManagerDefault.h"
#include "SmartData/Attribute.h"
#include "CProjectileManager.h"
#include "CutscenePlayer.h"
#include <vector>
#include <algorithm>
#include <functional>
#include <math.h>
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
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
#include "ECBase/ECDynArrayOps.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/Field.h"
#include "CCModule.h"
#include "Gff4/ImageView.h"
#include "Math/VectorUA4f.h"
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
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "AnimWeightRequests.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Physics/IPhysicsScene.h"
#include "Pathfinding/World.h"
#include "Math/CollisionOutputParameter.h"
#include "Gff4/TemplateView.h"
#include "LookAt.h"
#include "CRules.h"
#include "CAppearance.h"
#include "SoundEmitter.h"
#include "WStringMap.h"
#include <list>
#include <map>
#include <stdlib.h>
#include <string.h>
#include "MessageRegistry.h"
#include "ConversationData.h"
#include "AmbientDialogEntry.h"
#include "CAmbientDialogManager.h"
#include "ResourceHandle.h"
#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ConversationFile.h"
#include "LocString.h"
#include "Gff4/ValueRef.h"
#include "CCPlayer.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "MovementController.h"
#include "ObjectTimer.h"
#include "SEffectsHolder.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "PlotManager.h"
#include "CVirtualMachine.h"
#include "GameModeDialog.h"
#include "ECLog.h"
#include "EngineServices.h"
#include <string>
#include <cstring>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

#pragma intrinsic(_WriteBarrier)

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

// The tag's character at i, or its terminator when the tag is shorter (the same clamp as
// ECString::_Ptr_at_clamped 0x00403E00).

template __declspec(noinline) void std::vector<EC::Cutscene::Curve *>::resize(unsigned int);

extern const unsigned int DAT_00AF0468;

float g_shadowRangeOverrideSq = -1.0f;

using ECBase::ECString;

using Gff4::StructReader;

static __forceinline Gff4::Field *FieldById(StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline const wchar_t *ReadText(StructReader *reader, unsigned id, const wchar_t *fallback)
{
    return static_cast<const wchar_t *>(reader->ReadStringPtr(FieldById(reader, id), &fallback));
}

static __forceinline bool ReadFlag(StructReader *reader, unsigned id, unsigned char value, unsigned char &fallback)
{
    fallback = value;
    return reader->ReadByte(FieldById(reader, id), &fallback) != 0;
}

static __forceinline float ReadReal(StructReader *reader, unsigned id, const float &value)
{
    float fallback = value;
    return reader->ReadFloat(FieldById(reader, id), &fallback);
}

static __forceinline unsigned PreloadCount(const char *data, unsigned offset)
{
    if (data && offset != ~0u)
        return *reinterpret_cast<const unsigned *>(data + offset);
    return 0;
}

static __forceinline Gff4::ListReader ReadList(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned address = base + image->dataBase + offset;
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static __forceinline Gff4::ListReader ReadCurveList(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned data = base + image->dataBase;
            unsigned address = data + offset;
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static __forceinline Gff4::ListPtr ReadActionList(StructReader *reader, unsigned id)
{
    Gff4::ListPtr result;
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            Gff4::ImageHeader *image = reader->image;
            result.imageSize = reader->imageSize;
            result.list = reinterpret_cast<unsigned *>(reinterpret_cast<char *>(image) + image->dataBase + offset);
            result.block = reinterpret_cast<Gff4::Block *>(image);
            return result;
        }
    }
    result.list = 0;
    result.block = 0;
    result.imageSize = 0;
    return result;
}

#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

extern const double DAT_00ADE210;

extern Math::CollisionOutputParameter g_collisionOutputParameter;

class AnimBaseWield;

bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);

bool BuildAppearanceModel(CAppearance *appearance, AnimBase *entity, bool mode, unsigned id);

template <>
inline __declspec(noinline) std::vector<Math::CollisionOutputParameter>::size_type std::vector<
    Math::CollisionOutputParameter>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}

template __declspec(noinline) std::vector<unsigned int>::vector(std::vector<unsigned int>::size_type);

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template __declspec(noinline) std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::~ECDynArray()
{
}

namespace
{
__declspec(align(16)) struct RealignPose
{
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

static __forceinline bool IsPartyLeader(CCObject *object)
{
    CCParty *party = g_clientExoApp->GetParty();
    unsigned leader = party->leader.Get();
    return leader == object->CGameObject_data.Get();
}

} // namespace

extern const double g_secondsPerAnimationFrame;

template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorContains(std::vector<T> *records, void *, const T *value);

}

} // namespace EC

template <>
__forceinline EC::Cutscene::Actor::Action *&ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::operator[](unsigned i)
{
    if (i < size())
        return std::vector<EC::Cutscene::Actor::Action *>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;

typedef WStringMap<FollowerEntry> FollowerMap;

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

static __forceinline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
}

inline void PushBackUnique(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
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

// FUNCTION: 0x007E0D20
void *CutscenePlayer::AddActor(void *gff4Struct)
{
    EC::Cutscene::Actor *actor = 0;
    actor = new EC::Cutscene::Actor(static_cast<Gff4::StructReader *>(gff4Struct), this);
    if (actor->actorId != -1)
    {
        actors.push_back(actor);
        return actor;
    }
    gff4Struct = actor;
    delete actor;
    return 0;
}

extern float g_shadowRangeOverrideSq;

// NONMATCHING: 2 bytes differ; canonical return-by-value Quaternion::FromYawPitchRoll swaps its temporary stack slot (-80) with results.rotated (-64)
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
                            ->SetOrientation(&Quaternion::FromYawPitchRoll(
                                Vector3::ToAngle(vectors.yawFacing), Vector3::Elevation(&vectors.pitchFacing), 0.0f));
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

// FUNCTION: 0x007E1910
void CutscenePlayer::Load(StructReader *reader, bool loadResources)
{
    unsigned char flagDefault;
    warmUp = 0;
    animatic.Assign(ReadText(reader, 0x1390, L""));
    if (!scene)
    {
        if (g_clientExoApp && g_clientExoApp->GetModule())
            area = g_clientExoApp->GetModule()->CurrentArea();
        if (area)
            scene = area->scene;
        if (!scene)
            scene = g_graphics->GetCurrentScene();
        if (ReadFlag(reader, 0x139b, 1, flagDefault))
        {
            if (!scene || !area)
            {
                state = 6;
                return;
            }
        }
        if (area)
            ReadFlag(reader, 0x139b, 1, flagDefault);
    }
    stageResRef.Assign(ReadText(reader, 0x1399, L""));
    {
        float zero = 0.0f;
        runTime = reader->ReadFloat(FieldById(reader, 5000), &zero);
    }
    if (!EclipseGame::Get() || EclipseGame::Get()->captureFrameRate == 0.0f)
    {
        unsigned frameRate = 30;
        fps = static_cast<float>(reader->ReadDword(FieldById(reader, 5016), &frameRate));
    }
    lastFrame = static_cast<int>(fps * runTime);
    endScript.Assign(ReadText(reader, 5001, L""));
    blendtree = reader->ReadWStringById(5007, L"");
    if (blendtree.size() > 4)
        blendtreeName = blendtree.Left(blendtree.size() - 4);

    if (loadResources)
    {
        StructReader::ListPointer list;
        reader->MakeListReader(&list, FieldById(reader, 0x13ec));
        unsigned i = 0;
        char *data = list.data;
        unsigned offset = list.offset + 4;
        for (; i < PreloadCount(data, list.offset); ++i, offset += 4, data = list.data)
        {
            const wchar_t *filename = static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(data, offset));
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

    Gff4::ListReader actorList = ReadList(reader, 0x1450);
    for (unsigned i = 0; i < (actorList.first ? *actorList.first : 0); ++i)
    {
        StructReader actor = actorList.GetStructElement(i);
        if (actor.dataPtr)
            AddActor(&actor);
    }
    {
        Gff4::ListReader curves = ReadCurveList(reader, 0x1393);
        lodCurves.resize(curves.first ? *curves.first : 0);
        for (unsigned i = 0; i < (curves.first ? *curves.first : 0); ++i)
            lodCurves[i] = new EC::Cutscene::Curve(&curves.GetStructElement(i));
    }
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        Math::Vector4f position;
        reader->ReadFloatVector3(&position, FieldById(reader, 0x1396), &origin.x);
        lodOriginPos.v = position.v;
        Quaternion ori;
        lodOriginOri = *static_cast<Quaternion *>(
            reader->ReadFloatVector4ById(&ori, 0x1397, const_cast<Math::VectorUA4f *>(Math::VectorUA4f::UnitW())));
    }
    henchmanActions = ReadActionList(reader, 0x13bb);
    henchmanTag = reader->ReadWStringById(0x13ba, ECString());
    animSoundEvents = ReadFlag(reader, 0x1394, 1, flagDefault);
    playUntilVoCompletes = ReadFlag(reader, 0x139a, 0, flagDefault);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = ReadFlag(reader, 0x1395, 1, flagDefault);
    savedShadowRangeSq = g_shadowRangeOverrideSq;
    float range = ReadReal(reader, 0x139c, 30.0f);
    if (range > 0.0f)
        g_shadowRangeOverrideSq = range * range;
    lightOcclusion = ReadFlag(reader, 0x139d, 0, flagDefault);
    state = 0;
}

// FUNCTION: 0x007E0DD0
template <> FollowerMap::WStringMap(FollowerEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x007E0E90
template <> FollowerMap::~WStringMap()
{
}

static FollowerMap s_followerAniHackEntries((FollowerEntry()));

template __declspec(noinline) FollowerEntry &FollowerMap::Map::operator[](const ECBase::ECString &);

static __forceinline const wchar_t &FollowerCharAt(const ECBase::ECString &s, unsigned i)
{
    return i <= s.size() ? s.c_str()[i] : s.c_str()[s.size()];
}

static __forceinline void AppendFollowerAnimation(FollowerMap &entries, const ECBase::ECString &key,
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

static __forceinline void CopyFollowerLookup(FollowerMap::FindResult &dst, const FollowerMap::FindResult &src)
{
    dst.it = src.it;
    dst.found = src.found;
}

// FUNCTION: 0x007E2210
bool EC::Cutscene::Actor::FindFollowerAniHackEntry(void **outEntry)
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
                        C2DASource *sub = store->FindTableByName(&tableName);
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
                                        if (FollowerCharAt(cell, cell.size() - 1) == L'*')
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
        CopyFollowerLookup(entry, s_followerAniHackEntries.Find(creature->tagText.ToLowerAscii()));
        if (entry.found)
        {
            *outEntry = &entry.it->second;
            return true;
        }
    }
    return false;
}

// From src/Conversation/0x007D2170_Stage_GetBounds.cpp

__declspec(align(16)) struct BoundsVec4
{
    float x, y, z, w;
};

class CCArea;

class Conversation;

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

// Initialize the position components without changing the homogeneous
// component.
__forceinline float InitializePosition(Math::Vector4f &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
    return 0;
}

static __forceinline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.block = 0;
    actions.imageSize = 0;
}

struct GffImageSpan
{
    unsigned int *data;
    unsigned int size;
};

__forceinline bool ValidImage(const GffImageSpan &image)
{
    return image.data && image.size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456;
}

// FUNCTION: 0x007E26E0
CutscenePlayer::CutscenePlayer(const ECBase::ECString &resourceName)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation(InitializePosition(viewPosition), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation(InitializePosition(stagePosition), 0, 0, 1), stageResource(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((unsigned int)InitializePosition(conversationTurnOffset)), soundProjects(), jumpTarget(0.0f),
      skipped(false), preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri(InitializePosition(lodOriginPos), 0, 0, 1), henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    name = resourceName;
    cutsceneResource = Resources::Find(resourceName, DAT_00AF046C);
    if (!cutsceneResource.resource)
    {
        *(volatile int *)&state = 6;
        return;
    }
    unsigned int size = cutsceneResource.Size();
    unsigned int *data = (unsigned int *)cutsceneResource.Data();
    GffImageSpan image;
    image.data = data;
    image.size = size;
    if (!ValidImage(image))
    {
        state = 6;
        return;
    }
    int reader[4];
    ((Gff4::ImageView *)&image)->GetRootStructReader(reader);
    Load((Gff4::StructReader *)reader, true);
}

class Resource;

__forceinline void ZeroPosition(Math::Vector4f &v)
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
      stageOrientation((ZeroPosition(stagePosition), 0), 0, 0, 1), stageResource(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((ZeroPosition(conversationTurnOffset), 0)), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(), lodOriginOri((ZeroPosition(lodOriginPos), 0), 0, 0, 1),
      henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    this->name = name;
    Load(gff4Struct, true);
}

// The line getters use the embedded GFF image as their receiver.

enum DialogueLineResult
{
    DialogueFailed = -1,
    DialoguePassed,
    DialogueShown
};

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
            CCPlaceable *placeable = obj->AsPlaceable();
            if (iVar4 == 0 && placeable == 0)
                goto null_object;
            actor->bindRecord = reinterpret_cast<BindRecord *>(new BindRecordStorage);
            if (actor->bindRecord != 0)
            {
                if (iVar4 != 0)
                {
                    actor->SetMappedObject(iVar4->CGameObject_data.Get());
                    if (henchmanTag.size() != 0 && henchmanActor == 0)
                    {
                        if (iVar4->tagText == henchmanTag)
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
    void *result = 0;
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
    FollowerAniHackEntry *entry = static_cast<FollowerAniHackEntry *>(result);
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
            unsigned id;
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
                    if (!player->conversation || (player->stageAtCurrentLocation && IsPartyLeader(object)))
                        putBack = true;
                    else
                        putBack = false;
                    player->BindObjectToActor(actorId, object, putBack);
                    ECBase::ECDynArray<unsigned int> *used = &player->usedObjectIds;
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
                        model = static_cast<Graphics::IBaseObject *>(
                            g_graphics->CreateModelNodeFromFile(&modelResRef, &modelResRef, handle, -1, -1, 0));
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
                    union {
                        unsigned int word;
                        unsigned char byte;
                    } slot;
                    unsigned char s = 3;
                    slot.byte = s;
                    do
                    {
                        EquipWeaponModel(slot.word, app, (AnimBaseWield *)assembledEntity, ~0u);
                        ++s;
                        slot.byte = s;
                    } while (s < 5);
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
    ECBase::ECDynArray<GraphicsStructures::ILight *> *components =
        static_cast<ECBase::ECDynArray<GraphicsStructures::ILight *> *>(GetModelComponents());
    if (components)
    {
        unsigned count = components->size();
        for (unsigned i = 0; i < count; ++i)
        {
            (*components)[i]->MarkPriority();
        }
    }
    reinterpret_cast<Core::Vector *>(&clipRecords)->VectorReserveIfLarger<ClipRecord>(playAnimationCount);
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
            creature->GetAnimation()->SetBlendTreePriority((ECBase::ECString *)&player->blendtreeName, 0);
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
