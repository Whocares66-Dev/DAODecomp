#pragma once
// Drafted by tools/gen_headers.py for CameraRig: verify and fix; every line is
// from what matched files prove. sizeof 0x120 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"
#include "ChunkPool.h"
#include "CameraRigBehaviour.h"
template <> std::vector<void *>::~vector() throw();
template <> std::vector<unsigned int>::~vector() throw();
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::resize(size_type);
template <> void std::vector<int>::resize(size_type);
template <> std::vector<void *>::size_type std::vector<void *>::size() const;
#include "Map.h"
#include "Quaternion.h"
#include <stddef.h>
typedef unsigned int ObjectId;
class CameraRigBehaviour;
class CameraRigShake;
class CCObject;
class CutscenePlayer;

class CameraRig
{
  public:
    unsigned int AddBehaviour(int kind, int key); // 0x006C4430
    void ApplyPullInHit(const Math::Vector4f *hitPosition,
                        float dt);                        // 0x006C32C0
    void ClearBehaviours();                               // 0x006C4410
    void ClearPullIn();                                   // 0x006C2350
    CameraRigBehaviour *FindBehaviour(int kind, int key); // 0x006C2A90
    CCObject *FindObject(unsigned int objectId);          // 0x006C2850
    void FlagControllerBlocked();                         // 0x006C2930
    void *GetBehaviourCentre(float *out, void *record);   // 0x006C2950
    bool GetCutsceneCameraView(void *outPosition, void *outOrientation,
                               float *outFov);                    // 0x006C2320
    float GetObjectFade(unsigned int objectId);                   // 0x006C2550
    void *GetOrbitCentre(void *out);                              // 0x006C31A0
    void *GetOrbitDirection(void *out);                           // 0x006C31F0
    float *GetOrbitPlace(float *out);                             // 0x006C3270
    float GetOrbitRadius(CameraRigBehaviour *orbitRecord);        // 0x006C2360
    void *GetShakeOffset();                                       // 0x006C23E0
    float GetYawDegrees();                                        // 0x006C21C0
    bool HasBehaviour(int kind, int key);                         // 0x006C29F0
    bool HasLookAt();                                             // 0x006C3250
    bool HasOrbit();                                              // 0x006C3260
    bool IsFadedObject(const unsigned int &id);                   // 0x006C37A0
    bool IsPositionBlending();                                    // 0x006C3240
    bool IsSphereClear(void *position, bool wide);                // 0x006C28B0
    bool IsTrailCountdownRunning();                               // 0x0069F650 (folded: trailCountdown >= 0)
    Vector3 OrbitCloseOffset(const CameraRigBehaviour *src);      // 0x006C29B0
    void *OrbitFarOffset(void *__restrict out);                   // 0x006C29D0
    void ReleaseAllBehaviours();                                  // 0x006C3D60
    void ReleasePullIn(float dt);                                 // 0x006C35A0
    void RemoveBehaviour(int kind, int key);                      // 0x006C3960
    void SetCollisionMode(int mode, bool clearPullIn);            // 0x006C2890
    void SetCutscenePlayer(CutscenePlayer *player);               // 0x006C4AF0
    void SetFOV(float fov, float seconds, int easeKind);          // 0x006C4B20
    bool SetLookAt(const __m128 *position, const __m128 *target); // 0x006C3130
    void SetNearFadeTarget(float target, unsigned int objectId);  // 0x006C3C80
    void SetObjectFade(float alpha, unsigned int objectId);       // 0x006C2520
    bool SetOrbit(const Math::Vector4f *a, float b, float c, float d,
                  const Math::Vector4f *e); // 0x006C30D0
    void SetOrientation(Quaternion *q, float seconds,
                        bool easeKind); // 0x006C4EC0
    void SetPitch(float pitch);         // 0x006C2BC0
    void SetPosition(const Math::Vector4f *p, float seconds,
                     int easeKind);                 // 0x006C45F0
    bool SetPositionTarget(const __m128 *position); // 0x006C2B60
    void SetYaw(float value);                       // 0x006C2B90
    void SetZoom(float value);                      // 0x006C2BF0
    void StartLookAt(unsigned int objectId, __m128 *offset,
                     __m128 *focus); // 0x006C4A00
    void StartOrbit(unsigned id, Math::Vector4f *p, float closeRadius, float farRadius, float closePitch,
                    Math::Vector4f *focus); // 0x006C4790
    bool StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY,
                    float seconds);                              // 0x006C2390
    void Update(float dtSeconds);                                // 0x006C4C60
    bool UpdateCutsceneCamera(float dt, void *record);           // 0x006C27B0
    bool UpdateOrbit(float dt, CameraRigBehaviour *behaviour);   // 0x006C2C20
    bool UpdateLookAt(float dt, void *record);                   // 0x006C3010
    bool UpdatePositionBlend(float dt, CameraRigBehaviour *b);   // 0x006C2580
    void UpdatePullIn(float dt);                                 // 0x006C3710
    bool UpdateRotationBlend(float dt, CameraRigBehaviour *src); // 0x006C2680
    bool UpdateScalarBlend(float dt, CameraRigBehaviour *b);     // 0x006C2220
    void UpdateTacticalCollision();                              // 0x006C3180
    ~CameraRig();                                                // 0x006C4070
    CameraRig();                                                 // 0x006C3E80
    void FadeNearbyObjects(float dt);                            // 0x006C4130

    static const float s_defaultLimits[4]; // 0x00B107EC

    unsigned char trailing;             // +0x0 structs.csv
    char pad_0001[0x3];                 // +0x1 nothing proves a field here
    float trailCountdown;               // +0x4 structs.csv
    float pitchMax;                     // +0x8
    float pitchMin;                     // +0xC
    float unk10;                        // +0x10
    float unk14;                        // +0x14
    float measuredYaw;                  // +0x18
    float yaw;                          // +0x1C
    float measuredPitch;                // +0x20
    float zoom;                         // +0x24
    float measuredRadius;               // +0x28
    unsigned char unk2C;                // +0x2C
    char pad_002D[0x3];                 // +0x2D nothing proves a field here
    int collisionMode;                  // +0x30
    float pullIn;                       // +0x34
    float pullInReleaseSpeed;           // +0x38
    unsigned char pullInReleaseAllowed; // +0x3C structs.csv
    unsigned char snapZoom;             // +0x3D structs.csv
    char pad_003E[0x2];                 // +0x3E nothing proves a field here
    int orbitBlendMode;                 // +0x40
    float yawRate;                      // +0x44
    float pitchRate;                    // +0x48
    float orbitFarRadius;               // +0x4C
    float pitchKept;                    // +0x50
    char pad_0054[0xC];                 // +0x54 nothing proves a field here
    Math::Vector4f unk60;               // +0x60
    Math::Vector4f finalPosition;       // +0x70
    Math::Vector4f rawPosition;         // +0x80
    Quaternion orientation;             // +0x90
    float fieldOfViewDegrees;           // +0xA0
    inline const Math::Vector4f &GetFinalPosition() const
    {
        return finalPosition;
    }
    inline const Quaternion &GetOrientation() const
    {
        return orientation;
    }
    inline float GetFOV() const
    {
        return fieldOfViewDegrees;
    }
    ObjectId orbitObjectId;                              // +0xA4 structs.csv
    Map<unsigned int, float> nearFadeTargets;            // +0xA8 structs.csv
    ChunkPool<CameraRigBehaviour> behaviourPool;         // +0xBC
    ECBase::ECDynArray<CameraRigBehaviour *> behaviours; // +0x100 structs.csv
    CutscenePlayer *cutscenePlayer;                      // +0x110
    CameraRigShake *shake;                               // +0x114
    char pad_0118[0x8];                                  // +0x118 to the end, nothing proves a field
};
typedef char CameraRig_off_trailing[offsetof(CameraRig, trailing) == 0x0 ? 1 : -1];
typedef char CameraRig_off_trailCountdown[offsetof(CameraRig, trailCountdown) == 0x4 ? 1 : -1];
typedef char CameraRig_off_pitchMax[offsetof(CameraRig, pitchMax) == 0x8 ? 1 : -1];
typedef char CameraRig_off_pitchMin[offsetof(CameraRig, pitchMin) == 0xC ? 1 : -1];
typedef char CameraRig_off_measuredYaw[offsetof(CameraRig, measuredYaw) == 0x18 ? 1 : -1];
typedef char CameraRig_off_yaw[offsetof(CameraRig, yaw) == 0x1C ? 1 : -1];
typedef char CameraRig_off_measuredPitch[offsetof(CameraRig, measuredPitch) == 0x20 ? 1 : -1];
typedef char CameraRig_off_zoom[offsetof(CameraRig, zoom) == 0x24 ? 1 : -1];
typedef char CameraRig_off_measuredRadius[offsetof(CameraRig, measuredRadius) == 0x28 ? 1 : -1];
typedef char CameraRig_off_collisionMode[offsetof(CameraRig, collisionMode) == 0x30 ? 1 : -1];
typedef char CameraRig_off_pullIn[offsetof(CameraRig, pullIn) == 0x34 ? 1 : -1];
typedef char CameraRig_off_pullInReleaseSpeed[offsetof(CameraRig, pullInReleaseSpeed) == 0x38 ? 1 : -1];
typedef char CameraRig_off_pullInReleaseAllowed[offsetof(CameraRig, pullInReleaseAllowed) == 0x3C ? 1 : -1];
typedef char CameraRig_off_snapZoom[offsetof(CameraRig, snapZoom) == 0x3D ? 1 : -1];
typedef char CameraRig_off_orbitBlendMode[offsetof(CameraRig, orbitBlendMode) == 0x40 ? 1 : -1];
typedef char CameraRig_off_yawRate[offsetof(CameraRig, yawRate) == 0x44 ? 1 : -1];
typedef char CameraRig_off_pitchRate[offsetof(CameraRig, pitchRate) == 0x48 ? 1 : -1];
typedef char CameraRig_off_orbitFarRadius[offsetof(CameraRig, orbitFarRadius) == 0x4C ? 1 : -1];
typedef char CameraRig_off_pitchKept[offsetof(CameraRig, pitchKept) == 0x50 ? 1 : -1];
typedef char CameraRig_off_finalPosition[offsetof(CameraRig, finalPosition) == 0x70 ? 1 : -1];
typedef char CameraRig_off_rawPosition[offsetof(CameraRig, rawPosition) == 0x80 ? 1 : -1];
typedef char CameraRig_off_orientation[offsetof(CameraRig, orientation) == 0x90 ? 1 : -1];
typedef char CameraRig_off_fieldOfViewDegrees[offsetof(CameraRig, fieldOfViewDegrees) == 0xA0 ? 1 : -1];
typedef char CameraRig_off_orbitObjectId[offsetof(CameraRig, orbitObjectId) == 0xA4 ? 1 : -1];
typedef char CameraRig_off_nearFadeTargets[offsetof(CameraRig, nearFadeTargets) == 0xA8 ? 1 : -1];
typedef char CameraRig_off_behaviourPool[offsetof(CameraRig, behaviourPool) == 0xBC ? 1 : -1];
typedef char CameraRig_off_behaviours[offsetof(CameraRig, behaviours) == 0x100 ? 1 : -1];
typedef char CameraRig_off_cutscenePlayer[offsetof(CameraRig, cutscenePlayer) == 0x110 ? 1 : -1];
typedef char CameraRig_off_shake[offsetof(CameraRig, shake) == 0x114 ? 1 : -1];
typedef char CameraRig_size[sizeof(CameraRig) == 0x120 ? 1 : -1];
