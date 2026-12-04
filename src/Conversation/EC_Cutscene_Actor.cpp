#include "EC/Cutscene/Actor.h"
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
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CRoom.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "AnimWeightRequests.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Physics/IPhysicsScene.h"
#include "Pathfinding/World.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/VectorUA4f.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Conversation.h"
#include "LookAt.h"
#include "Stage.h"
#include "CRules.h"
#include "CAppearance.h"
#include "CutscenePlayer.h"
#include "SoundEmitter.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>
#include <list>
#include <map>
#include <vector>
#include "dao_vc8_intrin.h"
#include "Core/Vector.h"
#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;
extern Eclipse::IGraphicsInternal *g_graphics;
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
