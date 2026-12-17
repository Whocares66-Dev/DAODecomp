#pragma once
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"

class CCArea;
class CCObject;

// MovementController::Update (0x00A644E0) and CreateAnimController share this input.
// The constructor (0x0069F750) zeros each vector's xyz components and both pointers.
struct __declspec(align(16)) MoveUpdateFrame
{
    Pathfinding::Vector4f position;  // +0x00
    Pathfinding::Vector4f direction; // +0x10
    Pathfinding::Vector4f ground;    // +0x20
    int milliseconds;                // +0x30
    CCArea *area;                    // +0x34 (BuildModel stores GetArea())
    CCObject *target;                // +0x38
    MoveUpdateFrame()
        : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), ground(0.0f, 0.0f, 0.0f), area(0), target(0)
    {
    }
};
