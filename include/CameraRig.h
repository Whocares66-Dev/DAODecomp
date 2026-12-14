#pragma once
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"
#include "ChunkPool.h"
#include "CameraRigBehaviour.h"
#include "Map.h"
#include "Quaternion.h"

typedef unsigned int ObjectId;
class CameraRigShake;
class CCObject;
class CutscenePlayer;

// sizeof 0x120
class CameraRig
{
  public:
    unsigned int AddBehaviour(int kind, int key); // 0x006C4430
    void ApplyPullInHit(const Math::Vector4f *hitPosition,
                        float dt);                                                       // 0x006C32C0
    void ClearBehaviours();                                                              // 0x006C4410
    void ClearPullIn();                                                                  // 0x006C2350
    CameraRigBehaviour *FindBehaviour(int kind, int key);                                // 0x006C2A90
    CCObject *FindObject(unsigned int objectId);                                         // 0x006C2850
    void FlagControllerBlocked();                                                        // 0x006C2930
    Math::Vector4f *GetBehaviourCentre(Math::Vector4f *out, CameraRigBehaviour *record); // 0x006C2950
    bool GetCutsceneCameraView(Math::Vector4f *outPosition, Quaternion *outOrientation,
                               float *outFov);               // 0x006C2320
    float GetObjectFade(unsigned int objectId);              // 0x006C2550
    Math::Vector4f *GetOrbitCentre(Math::Vector4f *out);     // 0x006C31A0
    Math::Vector4f *GetOrbitDirection(Math::Vector4f *out);  // 0x006C31F0
    Math::Vector4f *GetOrbitPlace(Math::Vector4f *out);      // 0x006C3270
    float GetOrbitRadius(CameraRigBehaviour *orbitRecord);   // 0x006C2360
    Math::Vector4f *GetShakeOffset();                        // 0x006C23E0
    float GetYawDegrees();                                   // 0x006C21C0
    bool HasBehaviour(int kind, int key);                    // 0x006C29F0
    bool HasLookAt();                                        // 0x006C3250
    bool HasOrbit();                                         // 0x006C3260
    bool IsFadedObject(const unsigned int &id);              // 0x006C37A0
    bool IsPositionBlending();                               // 0x006C3240
    bool IsSphereClear(Math::Vector4f *position, bool wide); // 0x006C28B0
    bool IsTrailCountdownRunning();                          // 0x0069F650 (folded: trailCountdown >= 0)
    Vector3 OrbitCloseOffset(const CameraRigBehaviour *src); // 0x006C29B0
    Math::Vector4f OrbitFarOffset();                         // 0x006C29D0
    void ReleaseAllBehaviours();                             // 0x006C3D60
    void ReleasePullIn(float dt);                            // 0x006C35A0
    void RemoveBehaviour(int kind, int key);                 // 0x006C3960
    void SetCollisionMode(int mode, bool clearPullIn);       // 0x006C2890
    void SetCutscenePlayer(CutscenePlayer *player);          // 0x006C4AF0
    void SetFOV(float fov, float seconds, int easeKind);     // 0x006C4B20
    bool SetLookAt(const Math::Vector4f &position, const Math::Vector4f *target); // 0x006C3130
    void SetNearFadeTarget(float target, unsigned int objectId);                  // 0x006C3C80
    void SetObjectFade(float alpha, unsigned int objectId);                       // 0x006C2520
    bool SetOrbit(const Math::Vector4f &offset, float closeRadius, float farRadius, float closePitch,
                  const Math::Vector4f *focus); // 0x006C30D0
    void SetOrientation(Quaternion *q, float seconds,
                        bool amountIsDuration); // 0x006C4EC0
    void SetPitch(float pitch);                 // 0x006C2BC0
    void SetPosition(const Math::Vector4f *p, float seconds,
                     int easeKind);                         // 0x006C45F0
    bool SetPositionTarget(const Math::Vector4f *position); // 0x006C2B60
    void SetYaw(float value);                               // 0x006C2B90
    void SetZoom(float value);                              // 0x006C2BF0
    void StartLookAt(unsigned int objectId, const Math::Vector4f &offset,
                     const Math::Vector4f *focus); // 0x006C4A00
    void StartOrbit(unsigned id, const Math::Vector4f &offset, float closeRadius, float farRadius, float closePitch,
                    Math::Vector4f *focus); // 0x006C4790
    bool StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY,
                    float seconds);                                  // 0x006C2390
    void Update(float dtSeconds);                                    // 0x006C4C60
    bool UpdateCutsceneCamera(float dt, CameraRigBehaviour *record); // 0x006C27B0
    bool UpdateOrbit(float dt, CameraRigBehaviour *behaviour);       // 0x006C2C20
    bool UpdateLookAt(float dt, CameraRigBehaviour *record);         // 0x006C3010
    bool UpdatePositionBlend(float dt, CameraRigBehaviour *b);       // 0x006C2580
    void UpdatePullIn(float dt);                                     // 0x006C3710
    bool UpdateRotationBlend(float dt, CameraRigBehaviour *src);     // 0x006C2680
    bool UpdateScalarBlend(float dt, CameraRigBehaviour *b);         // 0x006C2220
    void UpdateTacticalCollision();                                  // 0x006C3180
    ~CameraRig();                                                    // 0x006C4070
    CameraRig();                                                     // 0x006C3E80
    void FadeNearbyObjects(float dt);                                // 0x006C4130

    static const float s_defaultLimits[4]; // 0x00B107EC

    unsigned char trailing;             // +0x0 structs.csv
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
    int collisionMode;                  // +0x30
    float pullIn;                       // +0x34
    float pullInReleaseSpeed;           // +0x38
    unsigned char pullInReleaseAllowed; // +0x3C structs.csv
    unsigned char snapZoom;             // +0x3D structs.csv
    int orbitBlendMode;                 // +0x40
    float yawRate;                      // +0x44
    float pitchRate;                    // +0x48
    float orbitFarRadius;               // +0x4C
    float pitchKept;                    // +0x50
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
};
