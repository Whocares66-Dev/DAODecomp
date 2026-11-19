// Candidate for 0x005D5600 CClientExoApp::IsObjectInDialogOrCutscene. Check: python tools/daocheck.py <this file>

class GameModeDialog {
public:
    char pad0[0x5c];
    int modeNumber;
    bool IsParticipant(unsigned int creatureId);
};

class GameModeCutscene {
public:
    bool HasActor(unsigned int objectId);
};

class GameModeController {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;

    bool IsObjectInDialogOrCutscene(unsigned int objectId);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005D5600
bool CClientExoApp::IsObjectInDialogOrCutscene(unsigned int objectId)
{
    if (gameModeController != 0) {
        GameModeDialog* mode = g_clientExoApp->gameModeController->currentModeObject;
        switch (mode->modeNumber) {
        case 4:
            return mode->IsParticipant(objectId);
        case 5:
            return ((GameModeCutscene*)mode)->HasActor(objectId);
        }
    }
    return false;
}
