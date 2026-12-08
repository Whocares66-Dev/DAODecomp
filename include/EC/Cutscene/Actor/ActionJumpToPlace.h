#pragma once
// EC::Cutscene::Actor::ActionJumpToPlace: 0x90 bytes (the allocation at
// 0x007DDDDE pushes 0x90 before the constructor 0x007DC580). Base Action (RTTI;
// its constructor 0x007DA530 is the first call). Vftable 0x00B23494, 9 slots:
// the scalar deleting destructor 0x007DC700, Update 0x007DC720, OnBind
// 0x007CD3C0 (slot 8); the others are shared stubs.
#include "ECBase/ECString.h"
#include "EC/Cutscene/Actor/Action.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <stddef.h>

namespace EC
{
namespace Cutscene
{
class Actor::ActionJumpToPlace : public Actor::Action
{
  public:
    ActionJumpToPlace(Gff4::StructReader *reader, Actor *actor); // 0x007DC580
    virtual void Update(float dt, float tLocal);                 // 0x007DC720
    virtual void OnBind();                                       // 0x007CD3C0

    ECBase::ECString placeTag; // +0x28: constructed (0x4C0D90) and assigned a
                                 // StructReader string (field 0x15CC pair)
    ECBase::ECString lookAtTag; // +0x44: the same
    unsigned char resolved;    // +0x60: stored 0 by the constructor
    Math::Vector4f placedPosition; // +0x70: x, y, z stored 0.0f (w not stored); Update reads it with movaps
    Quaternion placedOrientation;  // +0x80: stored (0, 0, 0, 1)
};
} // namespace Cutscene
} // namespace EC
typedef char EC__Cutscene__ActionJumpToPlace_size[sizeof(EC::Cutscene::Actor::ActionJumpToPlace) == 0x90 ? 1 : -1];
typedef char EC__Cutscene__ActionJumpToPlace_off_placedPosition
    [offsetof(EC::Cutscene::Actor::ActionJumpToPlace, placedPosition) == 0x70 ? 1 : -1];
typedef char EC__Cutscene__ActionJumpToPlace_off_placedOrientation
    [offsetof(EC::Cutscene::Actor::ActionJumpToPlace, placedOrientation) == 0x80 ? 1 : -1];
