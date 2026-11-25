// Candidate for 0x005DD5A0 CClientExoApp::PlayStartupMoviesOrReturnToStartMenu.

class GameModeMovie {
public:
    unsigned char PlayStartupMovies();
};

class GameModeControllerInner {
public:
    char pad0[0x28];
    GameModeMovie* modeMovie;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeControllerInner* inner;
};

class EngineServices {
public:
    static EngineServices* Get();
    char GetByte_0xE4();
};

class EclipseGame {
public:
    static EclipseGame* Get();
};

#include "CClientExoApp.h"


class EclipseGameData {
public:
    char pad0[0x158];
    unsigned field_0x158;
};

// FUNCTION: 0x005DD5A0
void CClientExoApp::PlayStartupMoviesOrReturnToStartMenu()
{
    GameModeMovie* movie = gameModeController->inner->modeMovie;
    char b = EngineServices::Get()->GetByte_0xE4();
    if (b != 1 && movie != 0) {
        EclipseGameData* g = (EclipseGameData*)EclipseGame::Get();
        if (!(g->field_0x158 > 0) && unk204 != 0) {
            if (movie->PlayStartupMovies() != 0)
                return;
        }
    }
    ReturnToStartMenu(0);
}
