#include "GameMode.h"

class GameModeHolder {
public:
    char pad0[0x24];
    GameMode* mode9;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeHolder* holder;
    bool HasLoadingRequest();
    bool IsLoading();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class SaveLoadProxy {
public:
    static bool CanSaveOrLoad();
};

// FUNCTION: 0x006CB740
bool SaveLoadProxy::CanSaveOrLoad()
{
    bool result = false;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        if (!gmc->HasLoadingRequest()) {
            if (!gmc->IsLoading()) {
                result = true;
            } else {
                GameMode* m = gmc->holder->mode9;
                if (m != 0) {
                    short k = m->GetLoadKind();
                    if (k != 2 && k != 3) {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}
