#pragma once
#include "LookAt.h"

class LookAt::AimInfo
{
  public:
    ~AimInfo();
    unsigned int targetHook; // +0x0
    void *buffer;            // +0x4
};
