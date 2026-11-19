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

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x204 - 0x118];
    int field_0x204;

    void ReturnToStartMenu(int showCredits);
    void PlayStartupMoviesOrReturnToStartMenu();
};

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
        if (!(g->field_0x158 > 0) && field_0x204 != 0) {
            if (movie->PlayStartupMovies() != 0)
                return;
        }
    }
    ReturnToStartMenu(0);
}
