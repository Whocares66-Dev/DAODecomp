#pragma once
#include "Pathfinding/Vector4f.h"

// The run-lean state of a MovementAnimController (size 0x30, allocated by
// MovementAnimController::LoadAppearance).
class LeanController
{
  public:
    LeanController();                                               // 0x00A6DE80
    virtual ~LeanController();                                      // 0x00A6DDB0 (the deleting form is compiler-made)
    float Update(unsigned int dtMs, const Math::Vector4f *heading); // 0x00A6DEE0
    float Decay(unsigned int dtMs);                                 // 0x00A6DDC0
    void Reset();                                                   // 0x00A6E200

    Pathfinding::Vector4f direction; // +0x10
    float lean;                      // +0x20
    float decayStep;                 // +0x24
    int hasDirection;                // +0x28
};
