#pragma once

#include <string>
#include <vector>
#include <xmmintrin.h>

#include "Gff4/StructReader.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "CutscenePlayer.h"
#include "EC/Cutscene/Curve.h"

class CAppearance;
namespace FacialAnimation { class FacialAnimationPlayer; }
namespace Graphics { class IBaseObject; }
namespace ECBase { class ECString; }

namespace EC { namespace Cutscene {
class LookAt;
class Creature;
class __declspec(align(16)) Actor {
public:
    class ActionAutoAdjustHeight;
    class ActionCameraFOV;
    class ActionChangeVisibility;
    class ActionHeadtracking;
    class ActionLightColor;
    class ActionLightRadius;
    class ActionMakeActiveCamera;
    class ActionOrientationFollowsCurve;
    class ActionPlayMovie;
    class ActionRotate;
    class ActionSetFog;
    class ActionSkipMarker;
    class ActionSnapToWalkmesh;
    class ActionSound;
    class ActionTogglePhysics;
    class ActionSpeakLine;
    class ActionMoveSpline;
    class ActionShake;
    class ActionLightIntensity;
    class ActionPlayAnimation;
    class ActionLinkToActor;
    class ActionFrameBufferEffect;
    class ActionJumpToCamera;
    class ActionJumpToPlace;
    class ActionDrawWeapon;
    class ActionAnimateFace;
    class ActionSetGore;
    class ClipRecord;
    class BlendGadRecord;
    void Reset();
    void ResetModelAnimation();
    bool HasRealignContAt(float time);
    float GetHeight();
    void StopActions();
    bool HasHeadtrackingAction();
    void CollectDependencies(void* list);
    void CollectStepTimes(float prev, float time, ::std::vector<float>& outTimes);
    void* AddAction(void* reader);
    void* FindConversationParticipant();
    void RemoveAnimation(::std::basic_string<wchar_t>*, ::std::basic_string<wchar_t>*);
    FacialAnimation::FacialAnimationPlayer* GetFacialAnimationPlayer();
    void* GetStagePlacePosition(void* out, void* placeTag);
    bool SnapToWalkmesh(float* position);
    void Advance(float dt, float t, bool flag);                     // 0x007DA1E0
    void UpdateBetweenCategories(int fromCategory, int toCategory, float t);
    Graphics::IBaseObject* GetModelHandle();                        // 0x007D0640
    float* GetStageLocalOrientation(float* out);                    // 0x007CF6F0
    void SetModelPlace(Math::Vector4f* position, unsigned char flag);  // 0x007CF450
    void SetOrientation(const Quaternion& orientation, bool flag);  // 0x007CDDE0
    class ModelHandle;
    class HookItem;
    Math::Vector4f GetPosition();
    Math::Vector4f* GetStageLocalPosition(Math::Vector4f*);
    float* GetStageLocalPosition(float*);
    void SetStagePlace(const Math::Vector4f*, int);
    void SetStageLocalOrientation(const Quaternion& orientation, int storeBase);  // 0x007CF6B0
    void SetLightColor(float*);
    void SetLightRadius(float);
    void SetLightIntensity(float);
    void* GetEntity();
    CAppearance* GetAppearanceRecord();
    void SetClothPhysics(unsigned char);
    Creature* GetMappedCreature();
    void SetVisible(bool);
    LookAt* GetLookAt();
    void GetModelPlacement(float*, float*, float*, unsigned int);
    void RealignOrientation(float);
    void AddExtendedGad(float time, float* position, float* orientation, unsigned char flag);  // 0x007D81E0
    class Action {
    public:
        Action(Gff4::StructReader* reader, Actor* actor);
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual int WantsSubsteps();
        virtual void OnBind();
        float EvalCurve(int curveIndex, float tLocal);
        void LoadCurves(void* gffStruct);
        float GetGroundDelta(void* placePosition);
        float start, stop;
        unsigned char type, category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        char pad15[3];
        ECBase::ECDynArray<Curve*> curves;
        __forceinline Curve*& CurveAt(unsigned int i) { return curves[i]; }
    };
    Action* CreateAction(Gff4::StructReader*);
    struct Position { float x, y, z, w; };
    int pad0[0x1c / 4];
    int actorId, room;
    unsigned char master;
    char pad25[0x64 - 0x25];
    float fov;
    int pad68[2];
    Position travelSlope;
    int cameraTarget;
    int pad84[3];
    Position basePosition;
    char padA0[0xe0 - 0xa0];
    Position originPos;
    Quaternion originOri;
    char pad100[0x150 - 0x100];
    CutscenePlayer* player;
    int pad154[2];
    bool hasHeadtrackingAction, headtrackingCacheValid;
    unsigned char realignWanted, realignSkipsToleranceTest, realigned, realignForced, movedThisStep;
    char pad163;
    float field_0x164;
    char pad168[0x3f0 - 0x168];
    int soundEmitterStorage[0x60 / 4];
    bool usesPose;
    char pad451[0x45c - 0x451];
    ::std::basic_string<wchar_t> treeName, poseClip, previousPoseClip, transitionClip;
    float poseTimeIn, transitionLength, poseSpeed, transitionDelay;
    bool posePlaying, transitionPlaying, previousPosePlaying;
    char pad4DF[0x518 - 0x4df];
    ECBase::ECDynArray<Action*> actions;
    ECBase::ECDynArray<ClipRecord> clipRecords;
    ECBase::ECDynArray<BlendGadRecord> blendList, extendedList;
};
} }

typedef std::vector<EC::Cutscene::Curve*> CurveVector;
template<> CurveVector::vector(size_type);
template<> void CurveVector::_Tidy() throw();

// VC8 uses the visible constructor body when allocating registers in ActionSound.
// The executable calls this constructor out of line.
__declspec(noinline) inline EC::Cutscene::Actor::Action::Action(Gff4::StructReader* reader, EC::Cutscene::Actor* actor)
    : start(0.0f), stop(0.0f), type(0xff), curves(0)
{
    Gff4::StructReader* const sr = *(Gff4::StructReader* volatile*)&reader;
    unsigned char b1 = 0;
    int buf[4];
    void* f = sr->GetTemplateView(buf)->FindFieldById(0x14b4);
    type = sr->ReadByte(f, &b1);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b5);
    start = sr->ReadFloat(f, (float*)&reader);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b6);
    stop = sr->ReadFloat(f, (float*)&reader);
    *(unsigned char*)&reader = 0xff;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b8);
    category = sr->ReadByte(f, (unsigned char*)&reader);
    firstFrame = true;
    LoadCurves(sr);
    this->actor = actor;
}
