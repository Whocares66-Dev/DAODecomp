class SaveGame {
public:
    void ForScript_SetCheatUsedFlag();
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCHEATUSEDFLAG(int, int);
};

// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    SaveGame* s = g_clientExoApp->saveGame;
    if (s != 0) {
        s->ForScript_SetCheatUsedFlag();
    }
    return 0;
}
