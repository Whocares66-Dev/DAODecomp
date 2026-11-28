#pragma once

namespace NXU
{
class NxSpringDesc
{
  public:
    void copyFrom(const NxSpringDesc &other, int unknown);
    float spring;      // +0x0 own, 1 files
    float damper;      // +0x4 own, 1 files
    float targetValue; // +0x8 own, 1 files
};
} // namespace NXU
