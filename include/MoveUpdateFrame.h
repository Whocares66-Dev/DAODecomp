#pragma once
#include "Math/Vector4f.h"

class CCArea;

class CCObject;

class MoveUpdateFrame
{
  public:
    MoveUpdateFrame();
    Math::Vector4f position;     // +0x0
    Math::Vector4f facing;       // +0x10
    Math::Vector4f groundNormal; // +0x20
    int dtMs;                    // +0x30
    CCArea *area;                // +0x34
    CCObject *targetObject;      // +0x38
};
