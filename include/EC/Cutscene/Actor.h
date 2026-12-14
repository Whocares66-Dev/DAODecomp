#pragma once

// EC::Cutscene::Actor: sizeof 0x560, 16-aligned (position/orientation quads sit
// at 16-byte offsets). Constructor 0x007DFC60, destructor 0x007E04E0; the
// member layout comes from structs.csv and the matched methods. Nested classes
// (Action and its subclasses) are defined by their own headers,
// EC/Cutscene/Actor/Action*.h.
#include <stddef.h>
#include <string>
#include <vector>
#include <xmmintrin.h>

#include "Core/ListQueue.h"
#include "Gff4/StructReader.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "CutscenePlayer.h"
#include "CAppearance.h"
#include "SoundEmitter.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Multithreading/SynchSafePointer.h"
namespace Animation
{
class AnimationTree;
}
struct Vector3;

class AnimBase;
class CCCreature;
class LookAt;
namespace FacialAnimation
{
class FacialAnimationPlayer;
}
namespace Graphics
{
class IBaseObject;
}
namespace GraphicsStructures
{
class ILight;
}

namespace EC
{
namespace Cutscene
{
class Creature;

class __declspec(align(16)) Actor
{
  public:
    class Action;
    class ActionAnimateFace;
    class ActionAutoAdjustHeight;
    class ActionCameraFOV;
    class ActionChangeVisibility;
    class ActionDrawWeapon;
    class ActionFrameBufferEffect;
    class ActionHeadtracking;
    class ActionJumpToCamera;
    class ActionJumpToPlace;
    class ActionLightColor;
    class ActionLightIntensity;
    class ActionLightRadius;
    class ActionLinkToActor;
    class ActionMakeActiveCamera;
    class ActionMoveSpline;
    class ActionOrientationFollowsCurve;
    class ActionPlayAnimation;
    class ActionPlayMovie;
    class ActionRotate;
    class ActionSetFog;
    class ActionSetGore;
    class ActionShake;
    class ActionSkipMarker;
    class ActionSnapToWalkmesh;
    class ActionSound;
    class ActionSpeakLine;
    class ActionTogglePhysics;
    class ModelHandle;
    class HookItem;

    class ClipRecord
    {
      public:
        ClipRecord();
        ClipRecord(const ECBase::ECString &name, const ECBase::ECString &clipName, float start, float stop,
                   ActionPlayAnimation *action);
        ClipRecord(const ClipRecord &src);
        bool operator==(const ClipRecord &other)
        {
            return name == other.name && desc == other.desc && startTime == other.startTime &&
                   stopTime == other.stopTime && action == other.action;
        }
        ECBase::ECString name;       // +0x00
        ECBase::ECString desc;       // +0x1C
        float startTime;             // +0x38
        float stopTime;              // +0x3C
        ActionPlayAnimation *action; // +0x40
    };

    class BlendGadRecord
    {
      public:
        // the default element resize(n, T()) copies: the identity orientation (0x007D7940)
        BlendGadRecord()
        {
            orientation.x = 0.0f;
            orientation.y = 0.0f;
            orientation.z = 0.0f;
            orientation.w = 1.0f;
        }
        float weight;           // +0x00
        float position[3];      // +0x04
        Quaternion orientation; // +0x10
        unsigned char flag;     // +0x20
    };

    // One row of GDA table 0x121 (FindFollowerAniHackEntry 0x007E2210 fills a
    // std::map keyed by the name (s_entries): the map value type of
    // std::map<ECString, FollowerAniHackEntry>. Size 0x3C: the copy constructor
    // 0x007D7640 copies the name (0x004C2510, 0x1C bytes) and two
    // ECDynArray<ECString> at +0x1C and +0x2C (0x004AC430); the default
    // constructor 0x007D7CE0 builds the name (0x004C0D90) and the two arrays with
    // count 0 (0x0040D670).
    class FollowerAniHackEntry
    {
      public:
        FollowerAniHackEntry();                                // 0x007D7CE0
        FollowerAniHackEntry(const FollowerAniHackEntry &src); // 0x007D7640
        ECBase::ECString name;                                 // +0x00
        ECBase::ECDynArray<ECBase::ECString> list0;            // +0x1C
        ECBase::ECDynArray<ECBase::ECString> list1;            // +0x2C
    };

    Actor(Gff4::StructReader *reader, CutscenePlayer *player); // 0x007DFC60
    ~Actor();                                                  // 0x007E04E0

    Action *AddAction(Gff4::StructReader *reader); // 0x007DEAC0
    void AddAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName,
                      float time);                           // 0x007CDF30
    void AddAnimationTree(const ECBase::ECString *animName); // 0x007DD8D0
    void AddBlendGad(float weight, float *position,
                     float *orientation); // 0x007D8180
    void AddExtendedGad(float time, float *position, float *orientation,
                        unsigned char flag);                  // 0x007D81E0
    void AddOverlayTree();                                    // 0x007DDA00
    void Advance(float dt, float t, bool flag);               // 0x007DA1E0
    void ApplyBlendGads();                                    // 0x007D8240
    void ApplyExtendedGads();                                 // 0x007D84A0
    void ApplyFollowerAniHack();                              // 0x007E33C0
    bool Bind();                                              // 0x007E36B0
    void ClearUnmaskedSlots(CAppearance *appearance);         // 0x007CD1C0
    void CollectDependencies(Core::ListQueue<Actor *> &list); // 0x007D7180
    void CollectStepTimes(float prev, float time,
                          ECBase::ECDynArray<float> &outTimes);         // 0x007D8B00
    Action *CreateAction(Gff4::StructReader *reader);                   // 0x007DDAA0
    void DetachCrust(int hostActorId, int crustActorId);                // 0x007D4410
    void DispatchMappedCreatureAnimationSounds();                       // 0x007CE560
    Conversation::Participant *FindConversationParticipant();           // 0x007CD250
    bool FindFollowerAniHackEntry(FollowerAniHackEntry **outEntry);     // 0x007E2210
    void ForceModelLevel(AnimBase *modelHolder);                        // 0x007CD160
    CAppearance *GetAppearanceRecord();                                 // 0x007CE5A0
    AnimBase *GetEntity();                                              // 0x007CF410
    Quaternion *GetExtendedGadOrientation(Quaternion *out);             // 0x007D3A90
    FacialAnimation::FacialAnimationPlayer *GetFacialAnimationPlayer(); // 0x007CE3A0
    float GetHeight();                                                  // 0x007CE5E0
    LookAt *GetLookAt();                                                // 0x007CF730
    CCCreature *GetMappedCreature();                                    // 0x007CDD10: CClientExoApp::GetCreatureById
                                                                        // 0x005D58C0's result
    ECBase::ECDynArray<GraphicsStructures::ILight *> *GetModelComponents(); // 0x007CD270
    Graphics::IBaseObject *GetModelHandle();                                // 0x007D0640
    void GetModelPlacement(Math::Vector4f *position, Quaternion *rotation, Quaternion *third,
                           bool resetFirst);                                                // 0x007D07A0
    Quaternion *GetOrientation(Quaternion *outQuaternion);                                  // 0x007CDEA0
    Math::Vector4f GetPosition();                                                           // 0x007CDD30
    Quaternion GetStageLocalOrientation();                                                  // 0x007CF6F0
    float *GetStageLocalOrientation(float *out);                                            // 0x007CF6F0
    Math::Vector4f *GetStageLocalPosition(Math::Vector4f *out);                             // 0x007CF640
    Math::Vector4f *GetStagePlacePosition(Math::Vector4f *out, ECBase::ECString *placeTag); // 0x007D3600
    bool HasHeadtrackingAction();                                                           // 0x007D09C0
    bool HasRealignContAt(float time);                                                      // 0x007D0A50
    void PlayOrUpdateAnimation(bool *playing, ECBase::ECString *treeName, ECBase::ECString *clipName, float clipTime,
                               float weight); // 0x007CE330
    void RealignOrientation(float time);      // 0x007D0850
    void ReleaseModelHandle();                // 0x007D0750
    void RemoveAnimation(ECBase::ECString *treeName,
                         ECBase::ECString *clipName); // 0x007CE290
    void UpdateBetweenCategories(int fromCategory, int toCategory, float t);
    void RemoveAnimationsNotCovering(float time); // 0x007D6080
    void Reset();                                 // 0x007D8920
    void ResetClipGads();                         // 0x007D3BC0
    void ResetModel();                            // 0x007CE410
    void ResetModelAnimation();                   // 0x007CE600
    void SetAnimationTime(ECBase::ECString *treeName, ECBase::ECString *clipName,
                          float clipTime); // 0x007CE1B0
    void SetAnimationWeight(ECBase::ECString *treeName, ECBase::ECString *clipName,
                            float weight);                         // 0x007CE0D0
    void SetClothPhysics(bool enable);                             // 0x007CF800
    void SetLightColor(const float *rgba);                         // 0x007D0C00
    void SetLightIntensity(float intensity);                       // 0x007D0C80
    void SetLightRadius(float radius);                             // 0x007D0B80
    void SetMappedObject(unsigned int objectId);                   // 0x007CD140
    void SetModel(Graphics::IBaseObject *newModel, bool borrowed); // 0x007DE970
    void SetModelPlace(Math::Vector4f *position,
                       bool storeBase); // 0x007CF450
    void SetOrientation(const Quaternion &quaternion,
                        bool storeAlso); // 0x007CDDE0
    void SetStageLocalOrientation(const Quaternion &orientation,
                                  bool storeBase); // 0x007CF6B0
    void SetStagePlace(const Math::Vector4f &localPosition,
                       bool storeBase);                   // 0x007D0660
    void SetVisible(bool visible);                        // 0x007D4220
    bool SnapToWalkmesh(float *position);                 // 0x007DA4F0
    void StopActions();                                   // 0x007D0B20
    bool TraceGroundHeight(float *position, float range); // 0x007D8EB0
    void UpdatePose(float t);                             // 0x007D6140
    void UpdatePoseTransition();                          // 0x007CE490
    void UpdateRoom();                                    // 0x007D06C0

    ECBase::ECString name;                // +0x0
    int actorId;                          // +0x1C
    int room;                             // +0x20
    bool master;                          // +0x24
    ECBase::ECString modelResRef;         // +0x28
    ECBase::ECString mappingTag;          // +0x44
    char mappingRequired;                 // +0x60
    float fov;                            // +0x64
    Math::Vector4f travelSlope;           // +0x70
    int cameraTarget;                     // +0x80
    Actor *cameraTargetActor;             // +0x84 (structs.csv: EC::Cutscene::Actor*)
    Math::Vector4f basePosition;          // +0x90
    Quaternion baseOrientation;           // +0xA0
    Math::Vector4f position;              // +0xB0
    Quaternion orientation;               // +0xC0
    Math::Vector4f stepStartPosition;     // +0xD0
    Math::Vector4f originPos;             // +0xE0
    Quaternion originOri;                 // +0xF0
    Math::Vector4f finalPos;              // +0x100
    Quaternion finalOri;                  // +0x110
    unsigned char hasClipTravelTransform; // +0x120
    Math::Vector4f clipTravelPosition;    // +0x130
    Quaternion clipTravelOrientation;     // +0x140
    CutscenePlayer *player;               // +0x150
    Graphics::IBaseObject *model;         // +0x154: ResetModelAnimation 0x007CE600 calls its slot 19
                                          // (+0x4C, AsAnimatable) and that IAnimatable's slot 39 (+0x9C)
    LookAt *lookAt;                       // +0x158
    bool hasHeadtrackingAction;           // +0x15C
    bool headtrackingCacheValid;          // +0x15D
    bool realignWanted;                   // +0x15E
    bool realignSkipsToleranceTest;       // +0x15F
    bool realigned;                       // +0x160
    bool realignForced;                   // +0x161
    bool movedThisStep;                   // +0x162
    float nextRealignTime;                // +0x164
    ECBase::ECHashMap<ECBase::ECString, Multithreading::SynchSafePointer<Animation::AnimationTree> >
        member168;                                   // +0x168 (0x4C: constructor 0x007DF4A0, destructor 0x007DF530)
    unsigned int playAnimationCount;                 // +0x1B4
    bool bound;                                      // +0x1B8
    bool modelNotOwned;                              // +0x1B9
    int boundPlaceableId;                            // +0x1BC
    unsigned int mappedCreatureId;                   // +0x1C0
    ECBase::ECString creatureResRef;                 // +0x1C4
    AnimBase *assembledEntity;                       // +0x1E0
    CAppearance appearance;                          // +0x1F0, 0x1F0 bytes
    unsigned short appearanceType;                   // +0x3E0
    SoundEmitter soundEmitter;                       // +0x3F0, 0x60 bytes
    bool usesPose;                                   // +0x450
    char poseHumanoid;                               // +0x451
    int pose;                                        // +0x454
    int previousPose;                                // +0x458
    ECBase::ECString treeName;                       // +0x45C
    ECBase::ECString poseClip;                       // +0x478
    ECBase::ECString previousPoseClip;               // +0x494
    ECBase::ECString transitionClip;                 // +0x4B0
    float poseTimeIn;                                // +0x4CC
    float transitionLength;                          // +0x4D0
    float poseSpeed;                                 // +0x4D4
    float transitionDelay;                           // +0x4D8
    bool posePlaying;                                // +0x4DC
    bool transitionPlaying;                          // +0x4DD
    bool previousPosePlaying;                        // +0x4DE
    bool followerRuleApplied;                        // +0x4DF
    bool followerEntryFound;                         // +0x4E0
    float animationWeightSum;                        // +0x4E4
    int lod;                                         // +0x4E8
    int ambientAnimPattern;                          // +0x4EC
    unsigned char inventoryMask;                     // +0x4F0
    CutscenePlayer::BindRecord *bindRecord;          // +0x4F4
    ECBase::ECDynArray<unsigned int> crustActorIds;  // +0x4F8
    int crustTarget;                                 // +0x508
    unsigned char crustApplied;                      // +0x50C
    float modelScale;                                // +0x510
    int lightSubsetCell;                             // +0x514
    ECBase::ECDynArray<Action *> actions;            // +0x518
    ECBase::ECDynArray<ClipRecord> clipRecords;      // +0x528
    ECBase::ECDynArray<BlendGadRecord> blendList;    // +0x538
    ECBase::ECDynArray<BlendGadRecord> extendedList; // +0x548
};
} // namespace Cutscene
} // namespace EC
