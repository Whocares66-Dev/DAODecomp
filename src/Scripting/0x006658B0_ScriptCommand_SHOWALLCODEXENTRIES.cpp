// Candidate for 0x006658B0 ScriptCommand::SHOWALLCODEXENTRIES.

class PlotManager {
public:
    void ShowAllCodexEntries();
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWALLCODEXENTRIES(int, int);
};

// FUNCTION: 0x006658B0
int ScriptCommand::SHOWALLCODEXENTRIES(int, int)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        party->plotManager->ShowAllCodexEntries();
    }
    return 0;
}
