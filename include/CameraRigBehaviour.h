#pragma once
#include "Quaternion.h"

class CameraRigBehaviour
{
  public:
    CameraRigBehaviour();
    int kind;                      // +0x0 own, 1 files; also: ? kind (used, 2 files)
    int key;                       // +0x4 own, 3 files
    char pad_0008[0x8];            // +0x8 unproven
    Math::Vector4f targetOrOffset; // +0x10 own, 1 files; also: Math::Vector4f
                                   // targetOrOffset (structs.csv, 1 files)
    Math::Vector4f startOrFocus;   // +0x20 own, 1 files; also: Math::Vector4f
                                   // startOrFocus (structs.csv, 1 files)
    float farRadius;               // +0x30 own, 1 files
    float yaw;                     // +0x34 own, 1 files
    float pitch;                   // +0x38 own, 1 files
    float unk3C;                   // +0x3C own, 1 files
    float closeRadius;             // +0x40 own, 1 files
    float unk44;                   // +0x44 own, 1 files
    float closePitch;              // +0x48 own, 1 files
    float unk4C;                   // +0x4C own, 1 files
    Math::Vector4f focus;          // +0x50 own, 1 files; also: Math::Vector4f focus
                                   // (structs.csv, 1 files)
    Quaternion targetOrientation;  // +0x60 own, 1 files
    Quaternion startOrientation;   // +0x70 own, 1 files
    float progress;                // +0x80 own, 1 files; also: union{float blendProgress;float
                                   // rotationAmount;float yawVelocity} progress (structs.csv, 1
                                   // files)
    float duration;                // +0x84 own, 1 files; also: union{float blendDuration;float
                                   // rotationAngle;float pitchVelocity} duration (structs.csv, 1
                                   // files)
    float fromValue;               // +0x88 own, 1 files; also: union{float scalarFrom;float
                                   // rotationProgress;float zoomTarget} fromValue (structs.csv,
                                   // 1 files)
    float toValue;                 // +0x8C own, 1 files; also: union{float scalarTo;float
                                   // zoomSpeed} toValue (structs.csv, 1 files)
    int easeOrObject;              // +0x90 own, 1 files; also: union{int easeKind;int
                                   // amountIsDuration;int objectId} easeOrObject (structs.csv,
                                   // 1 files)
    int unk94[3];                  // +0x94 own, 1 files
};
