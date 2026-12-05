#include "PCH/GamePCH.h"
#include "MoveUpdateFrame.h"

// From src/Game/0x0069F750_MoveUpdateFrame_MoveUpdateFrame.cpp
// FUNCTION: 0x0069F750
MoveUpdateFrame::MoveUpdateFrame()
    : position(0.0f, 0.0f, 0.0f), facing(0.0f, 0.0f, 0.0f), groundNormal(0.0f, 0.0f, 0.0f)
{
    area = 0;
    targetObject = 0;
}
