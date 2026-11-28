#pragma once
#include "ECBase/ECString.h"

namespace EC
{
namespace Cutscene
{
namespace Actor
{
class ClipRecord
{
  public:
    ClipRecord(const ECBase::ECString &name, const ECBase::ECString &clipName, float start, float stop, void *action);
    ClipRecord(const ClipRecord &src);
    ECBase::ECString name; // +0x0
    ECBase::ECString desc; // +0x1C
    float f38;             // +0x38
    float f3c;             // +0x3C
    int i40;               // +0x40
};
} // namespace Actor
} // namespace Cutscene
} // namespace EC
