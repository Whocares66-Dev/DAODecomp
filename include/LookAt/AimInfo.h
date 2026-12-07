#pragma once
#include "LookAt.h"
namespace Math { class Vector4f; }

class LookAt::AimInfo
{
  public:
    ~AimInfo();
    unsigned int targetHook; // +0x0
    Math::Vector4f *buffer;            // +0x4
};
