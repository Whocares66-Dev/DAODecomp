// Supply the literal-constructor overload omitted by the minimal shared string
// declaration. This adds no data members and leaves its verified layout intact.
#include "GameModeMovie.h"
#include "InputModes.h"

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputModeIn(int& slot, const ECBase::ECString& name)
{
    slot = 0;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


namespace GameModeController {
void RequestCameraReset();
}

#include "GameMode.h"


// FUNCTION: 0x006DBE20
void GameModeMovie::Leave(int arg)
{
    GameModeController::RequestCameraReset();
    GameMode::Leave(arg);
    DeactivateInputModeIn(arg, L"GameModeMovie");
}
