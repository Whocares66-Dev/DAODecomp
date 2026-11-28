#pragma once
#include "LookAt.h"

class LookAt::AimInfo
{
  public:
    ~AimInfo();
    unsigned int targetHook; // +0x0 used, 1 files [thin]
    void *buffer;            // +0x4 own, 1 files; also: Math::Vector4f* position (used, 1
                             // files)
};
