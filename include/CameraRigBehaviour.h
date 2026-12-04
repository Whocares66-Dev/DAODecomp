#pragma once
#include "Quaternion.h"

class CameraRigBehaviour
{
  public:
    CameraRigBehaviour();
    int kind;                      // +0x0
    int key;                       // +0x4
    char pad_0008[0x8];            // +0x8 unproven
    Math::Vector4f targetOrOffset; // +0x10
    Math::Vector4f startOrFocus;   // +0x20
    float farRadius;               // +0x30
    float yaw;                     // +0x34
    float pitch;                   // +0x38
    float unk3C;                   // +0x3C
    float closeRadius;             // +0x40
    float unk44;                   // +0x44
    float closePitch;              // +0x48
    float unk4C;                   // +0x4C
    Math::Vector4f focus;          // +0x50
    Quaternion targetOrientation;  // +0x60
    Quaternion startOrientation;   // +0x70
    float progress;                // +0x80
    float duration;                // +0x84
    float fromValue;               // +0x88
    float toValue;                 // +0x8C
    int easeOrObject;              // +0x90
    int unk94[3];                  // +0x94
};
