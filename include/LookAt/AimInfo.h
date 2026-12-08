#pragma once
#include "LookAt.h"

class LookAt::AimInfo
{
  public:
    ~AimInfo();
    unsigned int targetHook; // +0x0
    Math::Vector4f *position; // +0x4 (FillAttackTargetSlot: new Vector4f; read by GetModelEyePlacement 0x006CA450)
};
