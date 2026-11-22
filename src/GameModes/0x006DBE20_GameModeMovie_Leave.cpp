// Supply the literal-constructor overload omitted by the minimal shared string
// declaration. This adds no data members and leaves its verified layout intact.
#define cap cap; wstring(const wchar_t*)
#include "InputModes.h"
#undef cap

namespace GameModeController {
void RequestCameraReset();
}

class GameMode {
public:
    void Leave(int arg);
};

class GameModeMovie : public GameMode {
public:
    void Leave(int arg);
};

// FUNCTION: 0x006DBE20
void GameModeMovie::Leave(int arg)
{
    GameModeController::RequestCameraReset();
    GameMode::Leave(arg);
    std::wstring name(L"GameModeMovie");
    arg = 0;
    ((InputModes*)InputModes::Get())->Deactivate(&arg, &name);
}
