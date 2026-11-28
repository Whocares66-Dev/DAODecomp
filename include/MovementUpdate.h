#pragma once
// MovementUpdate: one frame's input to MovementController::Update 0x00A644E0,
// built on the stack by CCCreature::UpdateMovement 0x006BB890 (16-aligned,
// 0x40 bytes: the constructor's fldz/fst run zeroes x, y, z of the three
// vectors at +0x00/+0x10/+0x20 and stores 0 to +0x34 and +0x38; +0x30 is
// written right after).
#include <stddef.h>
#include "Math/Vector4f.h"

class CCObject;
class CCArea;

struct __declspec(align(16)) MovementUpdate
{
    Math::Vector4f position;  // +0x00 (0x006BB960: the creature's position, movaps)
    Math::Vector4f direction; // +0x10 (0x006BB974: its orientation, z cleared, normalized)
    Math::Vector4f ground;    // +0x20 (0x006BB9A7: CCObject::groundVector)
    int milliseconds;         // +0x30 (0x006BB94C: (int)(dt * 1000.0))
    CCArea *area;             // +0x34 (0x006BB967: GetArea())
    CCObject *target;         // +0x38 (0x006BB9C6: GetObjectById(moveTargetId))

    MovementUpdate()
        : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), ground(0.0f, 0.0f, 0.0f), area(0), target(0)
    {
    }
};

typedef char MovementUpdate_milliseconds_at_0x30[offsetof(MovementUpdate, milliseconds) == 0x30 ? 1 : -1];
typedef char MovementUpdate_size_0x40[sizeof(MovementUpdate) == 0x40 ? 1 : -1];
