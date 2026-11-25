#pragma once

// EC::Cutscene::Actor: sizeof 0x560, 16-aligned (position/orientation quads sit at 16-byte offsets).
// Constructor 0x007DFC60, destructor 0x007E04E0; the member layout comes from structs.csv and the matched
// methods. Nested classes (Action and its subclasses) are defined by their own headers, EC/Cutscene/Actor/Action*.h.
#include <stddef.h>
#include <string>
#include <vector>
#include <xmmintrin.h>

#include "Gff4/StructReader.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "CutscenePlayer.h"
#include "CAppearance.h"
#include "SoundEmitter.h"
#include "EC/Cutscene/ActorMember168.h"

class AnimBase;
class CCCreature;
namespace FacialAnimation { class FacialAnimationPlayer; }
namespace Graphics { class IBaseObject; }

namespace EC { namespace Cutscene {
class LookAt;
class Creature;

class __declspec(align(16)) Actor {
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
    class ClipRecord;
    class BlendGadRecord;
    class ModelHandle;
    class HookItem;

    // One row of GDA table 0x121 (FindFollowerAniHackEntry 0x007E2210 fills a std::map keyed by the name (s_entries):
    // the map value type of std::map<ECString, FollowerAniHackEntry>. Size 0x3C: the copy constructor
    // 0x007D7640 copies the name (0x004C2510, 0x1C bytes) and two ECDynArray<ECString> at +0x1C and +0x2C (0x004AC430);
    // the default constructor 0x007D7CE0 builds the name (0x004C0D90) and the two arrays with count 0 (0x0040D670).
    class FollowerAniHackEntry {
    public:
        FollowerAniHackEntry();                                 // 0x007D7CE0
        FollowerAniHackEntry(const FollowerAniHackEntry& src);  // 0x007D7640
        ECBase::ECString name;                                  // +0x00
        ECBase::ECDynArray<ECBase::ECString> list0;             // +0x1C
        ECBase::ECDynArray<ECBase::ECString> list1;             // +0x2C
    };

    Actor(Gff4::StructReader* reader, CutscenePlayer* player);  // 0x007DFC60
    ~Actor();  // 0x007E04E0

    void* AddAction(void* reader);  // 0x007DEAC0
    void AddAnimation(std::wstring* treeName, std::wstring* clipName, float time);  // 0x007CDF30
    void AddAnimationTree(void* animName);  // 0x007DD8D0
    void AddBlendGad(float weight, float* position, float* orientation);  // 0x007D8180
    void AddExtendedGad(float time, float* position, float* orientation, unsigned char flag);  // 0x007D81E0
    void AddOverlayTree();  // 0x007DDA00
    void Advance(float dt, float t, bool flag);  // 0x007DA1E0
    void ApplyExtendedGads();  // 0x007D84A0
    bool Bind();  // 0x007E36B0
    void ClearUnmaskedSlots(void* appearance);  // 0x007CD1C0
    void CollectDependencies(void* list);  // 0x007D7180
    void CollectStepTimes(float prev, float time, std::vector<float>& outTimes);  // 0x007D8B00
    Action* CreateAction(Gff4::StructReader* reader);  // 0x007DDAA0
    void DetachCrust(int hostActorId, int crustActorId);  // 0x007D4410
    void DispatchMappedCreatureAnimationSounds();  // 0x007CE560
    void* FindConversationParticipant();  // 0x007CD250
    bool FindFollowerAniHackEntry(void** outEntry);  // 0x007E2210
    void ForceModelLevel(AnimBase* modelHolder);  // 0x007CD160
    void* GetAppearanceRecord();  // 0x007CE5A0
    AnimBase* GetEntity();  // 0x007CF410
    void* GetExtendedGadOrientation(void* outQuat);  // 0x007D3A90
    void* GetFacialAnimationPlayer();  // 0x007CE3A0
    float GetHeight();  // 0x007CE5E0
    void* GetLookAt();  // 0x007CF730
    CCCreature* GetMappedCreature();  // 0x007CDD10: CClientExoApp::GetCreatureById 0x005D58C0's result
    void* GetModelComponents();  // 0x007CD270
    void* GetModelHandle();  // 0x007D0640
    void GetModelPlacement(float* position, float* rotation, float* third, bool resetFirst);  // 0x007D07A0
    void* GetOrientation(void* outQuaternion);  // 0x007CDEA0
    void* GetPosition(void* outPosition);  // 0x007CDD30
    float* GetStageLocalOrientation(float* out);  // 0x007CF6F0
    float* GetStageLocalPosition(float* out);  // 0x007CF640
    void* GetStagePlacePosition(void* out, void* placeTag);  // 0x007D3600
    bool HasHeadtrackingAction();  // 0x007D09C0
    bool HasRealignContAt(float time);  // 0x007D0A50
    void PlayOrUpdateAnimation(bool* playing, void* treeName, void* clipName, float clipTime, float weight);  // 0x007CE330
    void RealignOrientation(float time);  // 0x007D0850
    void ReleaseModelHandle();  // 0x007D0750
    void RemoveAnimation(std::wstring* treeName, std::wstring* clipName);  // 0x007CE290
    void RemoveAnimationsNotCovering(float time);  // 0x007D6080
    void Reset();  // 0x007D8920
    void ResetClipGads();  // 0x007D3BC0
    void ResetModel();  // 0x007CE410
    void ResetModelAnimation();  // 0x007CE600
    void SetAnimationTime(void* treeName, void* clipName, float clipTime);  // 0x007CE1B0
    void SetAnimationWeight(std::wstring* treeName, std::wstring* clipName, float weight);  // 0x007CE0D0
    void SetClothPhysics(bool enable);  // 0x007CF800
    void SetLightColor(const float* rgba);  // 0x007D0C00
    void SetLightIntensity(float intensity);  // 0x007D0C80
    void SetLightRadius(float radius);  // 0x007D0B80
    void SetMappedObject(unsigned int objectId);  // 0x007CD140
    void SetModel(Graphics::IBaseObject* newModel, bool borrowed);  // 0x007DE970
    void SetModelPlace(Math::Vector4f* position, unsigned char storeBase);  // 0x007CF450
    void SetOrientation(void* quaternion, bool storeAlso);  // 0x007CDDE0
    void SetStageLocalOrientation(float* orientation, int storeBase);  // 0x007CF6B0
    void SetStagePlace(const Math::Vector4f* localPosition, int flag);  // 0x007D0660
    void SetVisible(bool visible);  // 0x007D4220
    bool SnapToWalkmesh(float* position);  // 0x007DA4F0
    void StopActions();  // 0x007D0B20
    void UpdatePose(float t);  // 0x007D6140
    void UpdatePoseTransition();  // 0x007CE490
    void UpdateRoom();  // 0x007D06C0

    std::wstring name;  // +0x0
    int actorId;  // +0x1C
    int room;  // +0x20
    bool master;  // +0x24
    char pad_0025[0x3];
    ECBase::ECString modelResRef;  // +0x28
    std::wstring mappingTag;  // +0x44
    char mappingRequired;  // +0x60
    char pad_0061[0x3];
    float fov;  // +0x64
    char pad_0068[0x8];
    float travelSlope[4];  // +0x70
    int cameraTarget;  // +0x80
    Actor* cameraTargetActor;  // +0x84 (structs.csv: EC::Cutscene::Actor*)
    char pad_0088[0x8];
    Math::Vector4f basePosition;  // +0x90
    Quaternion baseOrientation;  // +0xA0
    Math::Vector4f position;  // +0xB0
    Quaternion orientation;  // +0xC0
    char stepStartPosition[16];  // +0xD0
    char originPos[16];  // +0xE0
    char originOri[16];  // +0xF0
    char finalPos[16];  // +0x100
    char finalOri[16];  // +0x110
    char pad_0120[0x10];
    char clipTravelPosition[16];  // +0x130
    char clipTravelOrientation[16];  // +0x140
    CutscenePlayer* player;  // +0x150
    Graphics::IBaseObject* model;  // +0x154: ResetModelAnimation 0x007CE600 calls its slot 19 (+0x4C, AsAnimatable) and that IAnimatable's slot 39 (+0x9C)
    LookAt* lookAt;  // +0x158
    char hasHeadtrackingAction;  // +0x15C
    char headtrackingCacheValid;  // +0x15D
    bool realignWanted;  // +0x15E
    bool realignSkipsToleranceTest;  // +0x15F
    bool realigned;  // +0x160
    bool realignForced;  // +0x161
    bool movedThisStep;  // +0x162
    char pad_0163[0x1];
    float unk164;  // +0x164
    ActorMember168 member168;  // +0x168 (StringMap<SynchSafePointer>, 0x4C)
    unsigned int playAnimationCount;  // +0x1B4
    bool bound;  // +0x1B8
    bool modelNotOwned;  // +0x1B9
    char pad_01BA[0x2];
    int boundPlaceableId;  // +0x1BC
    unsigned int mappedCreatureId;  // +0x1C0
    ECBase::ECString creatureResRef;  // +0x1C4
    AnimBase* assembledEntity;  // +0x1E0
    char pad_01E4[0xC];
    CAppearance appearance;  // +0x1F0, 0x1F0 bytes
    unsigned short appearanceType;  // +0x3E0
    char pad_03E2[0xE];
    SoundEmitter soundEmitter;  // +0x3F0, 0x60 bytes
    bool usesPose;  // +0x450
    char poseHumanoid;  // +0x451
    char pad_0452[0x2];
    int pose;  // +0x454
    int previousPose;  // +0x458
    std::wstring treeName;  // +0x45C
    std::wstring poseClip;  // +0x478
    ECBase::ECString previousPoseClip;  // +0x494
    ECBase::ECString transitionClip;  // +0x4B0
    float poseTimeIn;  // +0x4CC
    float transitionLength;  // +0x4D0
    int poseSpeed;  // +0x4D4
    float transitionDelay;  // +0x4D8
    char posePlaying;  // +0x4DC
    char transitionPlaying;  // +0x4DD
    char previousPosePlaying;  // +0x4DE
    bool followerRuleApplied;  // +0x4DF
    char followerEntryFound;  // +0x4E0
    char pad_04E1[0x3];
    int animationWeightSum;  // +0x4E4
    int lod;  // +0x4E8
    int ambientAnimPattern;  // +0x4EC
    unsigned char inventoryMask;  // +0x4F0
    char pad_04F1[0x3];
    CutscenePlayer::BindRecord* bindRecord;  // +0x4F4
    std::vector<unsigned int> crustActorIds;  // +0x4F8
    int crustTarget;  // +0x508
    unsigned char crustApplied;  // +0x50C
    char pad_050D[0x3];
    float modelScale;  // +0x510
    int lightSubsetCell;  // +0x514
    ECBase::ECDynArray<Action*> actions;  // +0x518
    ECBase::ECDynArray<ClipRecord> clipRecords;  // +0x528
    ECBase::ECDynArray<BlendGadRecord> blendList;  // +0x538
    ECBase::ECDynArray<BlendGadRecord> extendedList;  // +0x548
    char pad_0558[0x8];
};

typedef char chk_Actor_size[sizeof(Actor) == 0x560 ? 1 : -1];
typedef char chk_Actor_member168[offsetof(Actor, member168) == 0x168 ? 1 : -1];
typedef char chk_Actor_appearance[offsetof(Actor, appearance) == 0x1F0 ? 1 : -1];
typedef char chk_Actor_soundEmitter[offsetof(Actor, soundEmitter) == 0x3F0 ? 1 : -1];
typedef char chk_Actor_usesPose[offsetof(Actor, usesPose) == 0x450 ? 1 : -1];
typedef char chk_Actor_treeName[offsetof(Actor, treeName) == 0x45C ? 1 : -1];
typedef char chk_Actor_bindRecord[offsetof(Actor, bindRecord) == 0x4F4 ? 1 : -1];
typedef char chk_Actor_actions[offsetof(Actor, actions) == 0x518 ? 1 : -1];
typedef char chk_Actor_extendedList[offsetof(Actor, extendedList) == 0x548 ? 1 : -1];
} }
