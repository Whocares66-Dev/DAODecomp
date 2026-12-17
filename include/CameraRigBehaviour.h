#pragma once
#include "Quaternion.h"
#include "Pathfinding/Vector4f.h"

class CameraRigBehaviour
{
  public:
    CameraRigBehaviour();
    int kind;                             // +0x0
    int key;                              // +0x4
    Pathfinding::Vector4f targetOrOffset; // +0x10
    Pathfinding::Vector4f startOrFocus;   // +0x20
    Pathfinding::Vector4f farSpherical;   // +0x30 radius, yaw, pitch
    Pathfinding::Vector4f closeSpherical; // +0x40 radius, yaw, pitch
    Pathfinding::Vector4f focus;          // +0x50
    Quaternion targetOrientation;         // +0x60
    Quaternion startOrientation;          // +0x70
    union {
        float blendProgress; // +0x80
        float rotationAmount;
        float yawVelocity;
    };
    union {
        float blendDuration; // +0x84
        float rotationAngle;
        float pitchVelocity;
    };
    union {
        float scalarFrom; // +0x88
        float rotationProgress;
        float zoomTarget;
    };
    union {
        float scalarTo; // +0x8C
        float zoomSpeed;
    };
    union {
        int easeKind; // +0x90
        int amountIsDuration;
        unsigned int objectId;
    };
};
