#include "PCH/GamePCH.h"
#include "GameModeFixed.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "InputModes.h"
#include "Game/ScriptConstants.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"

// From src/GameModes/0x0076D190_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D190
GameModeFixed::GameModeFixed(GameModeController *a, CameraRig *b) : GameMode(a, b)
{
    modeNumber = ScriptConst::GM_FIXED;
}

// From src/GameModes/0x0076D1D0_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D1D0
GameModeFixed::~GameModeFixed()
{
}

// From src/GameModes/0x0076D1F0_GameModeFixed_Enter.cpp
// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeFixed");
}

// From src/GameModes/0x0076D270_GameModeFixed_Leave.cpp
// FUNCTION: 0x0076D270
void GameModeFixed::Leave(int arg)
{
    DeactivateInputMode(0, L"GameModeFixed");
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076D300 [thunk]:GameModeFixed::`vector deleting destructor'

// FUNCTION: 0x0076D310 [thunk]:GameModeFixed::`vector deleting destructor'

// FUNCTION: 0x0076D320 [thunk]:GameModeFixed::`vector deleting destructor'

// FUNCTION: 0x0076D330 GameModeFixed::`scalar deleting destructor'

// From src/GameModes/0x0076D350_GameModeFixed_GetCameraPose.cpp
// FUNCTION: 0x0076D350
void GameModeFixed::GetCameraPose(Math::Vector4f *outPosition, Quaternion *outOrientation)
{
    outPosition->v = Math::Vector4f(0.0f, 0.0f, 6.0f).v;
    *outOrientation = Quaternion::FromYawPitchRoll(0.0f, 30.0f, 0.0f);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeFixed::IsBaseMode()
{
    return 1;
}

// FUNCTION: 0x00AD2A30 `dynamic initializer for 'DAT_00c375e0''
// FUNCTION: 0x00AD7D40 `dynamic atexit destructor for 'DAT_00c375e0''
MapWithDescriptor DAT_00c375e0((LocString()));
// FUNCTION: 0x00AD2A60 `dynamic initializer for 'DAT_00c37618''
// FUNCTION: 0x00AD7D50 `dynamic atexit destructor for 'DAT_00c37618''
MapWithDescriptor DAT_00c37618((LocString()));
// FUNCTION: 0x00AD2A90 `dynamic initializer for 'DAT_00c37650''
// FUNCTION: 0x00AD7D60 `dynamic atexit destructor for 'DAT_00c37650''
MapWithDescriptor DAT_00c37650((LocString()));
// FUNCTION: 0x00AD2AC0 `dynamic initializer for 'DAT_00c37688''
// FUNCTION: 0x00AD7D70 `dynamic atexit destructor for 'DAT_00c37688''
MapWithDescriptor DAT_00c37688((LocString()));
