#pragma once

#include <vector>
#include <xmmintrin.h>

#include "Gff4/StructReader.h"

namespace ECBase {
class ECString;
template<class T> class ECDynArray : public ::std::vector<T> {
public:
    using ::std::vector<T>::_Myfirst;
    using ::std::vector<T>::_Mylast;
    ECDynArray(unsigned int n) : ::std::vector<T>(n) {}
    void DeleteAll(bool freeStorage);
    void RemoveAt(unsigned int index);
    void _Tidy(char built);
    static T s_default;
    static __forceinline T& At(::std::vector<T>& values, unsigned int i) {
        if (i < values.size()) return values[i];
        return s_default;
    }
    __forceinline T& operator[](unsigned int i) { return At(*this, i); }
};
}

class CAppearance;
struct __declspec(align(16)) Vec4 { float x, y, z, w; };
struct Quaternion {
    float x, y, z, w;
    static void* RotateVector(void* out, void* q, void* v);
    static Quaternion* FromYawPitchRoll(Quaternion*, float, float, float);
    static Quaternion* Multiply(Quaternion*, const Quaternion&, const Quaternion&);
};
namespace FacialAnimation { class FacialAnimationPlayer; }
namespace EC { namespace Cutscene { class Actor; } }

class Conversation;
namespace Gff4 { class Block; }
struct CutscenePlayer {
    bool LoadSoundProject(const ::std::basic_string<wchar_t>&);
    int pad0;
    float fps;
    float firstSkipTime;
    float clock;
    char pad10[0x94 - 0x10];
    int state;
    int pad98[2];
    Vec4 stagePosition;
    Vec4 stageOrientation;
    char padC0[0x118 - 0xc0];
    unsigned char field_0x118;
    bool playedThrough;
    char pad11A[4];
    unsigned char field_0x11e;
    char pad11F[0x15c - 0x11f];
    ::std::basic_string<wchar_t> blendtreeName;
    char pad178[0x190 - 0x178];
    ::std::vector<float> skipTimes;
    char pad1A0[0x1b4 - 0x1a0];
    bool skipped;
    char pad1B5[0x1c8 - 0x1b5];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;
    EC::Cutscene::Actor* activeCamera;
    char pad1DC[0x22c - 0x1dc];
    EC::Cutscene::Actor* henchmanActor;
    unsigned int* henchmanActions;
    Gff4::Block* henchmanActions1;
    unsigned int henchmanActions2;
    Conversation* conversation;
    char pad240[0x250 - 0x240];
    void ApplyHenchmanActions();
    EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString&, float);
    EC::Cutscene::Actor* FindActorById(int);
};

namespace EC { namespace Cutscene {
class Curve {
public:
    Curve(void*);
    float ValueAt(float);
    float SlopeAt(float);
    int pad0;
    struct Vertices {
        int* count;
        bool HasKeys() const { return count && *count > 0; }
    } vertices;
    char pad08[0x2c - 8];
};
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
    Vec4 GetPosition();
    Vec4* GetStageLocalPosition(Vec4*);
    float* GetStageLocalPosition(float*);
    void SetStagePlace(const Vec4*, int);
    void SetStageLocalOrientation(float*, int);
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
        std::vector<Curve*> curves;
        __forceinline Curve*& CurveAt(unsigned int i) { return ECBase::ECDynArray<Curve*>::At(curves, i); }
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
