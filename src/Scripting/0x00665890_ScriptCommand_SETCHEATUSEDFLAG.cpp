class ScriptBackend {
public:
    void ForScript_SetCheatUsedFlag();
};

class CClientExoApp {
public:
    char pad0[0x14C];
    ScriptBackend* scriptBackend;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCHEATUSEDFLAG(int, int);
};

// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    ScriptBackend* b = g_clientExoApp->scriptBackend;
    if (b != 0) {
        b->ForScript_SetCheatUsedFlag();
    }
    return 0;
}
