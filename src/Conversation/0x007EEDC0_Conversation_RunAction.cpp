namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class PlotManager {
public:
    void SetPlotFlag(void* guid, int flag, bool value, bool callScript, unsigned int owner);
};

class CVirtualMachine {
public:
    int RunScript(std::wstring* script, unsigned int owner, int flag, int value);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x210 - 0xd4];
    int conversationParameter;
    unsigned char conversationAmbient;
};

extern CClientExoApp* volatile g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class Conversation {
public:
    char pad0[0x28];
    unsigned int ownerId;
    unsigned int otherId;
    unsigned int playerId;
    unsigned char dialogueModeEntered;
    unsigned char ambient;
    bool RunAction(const wchar_t* script, int scriptParameter, const wchar_t* plotGuid, int plotFlag, bool plotValue);
};

// FUNCTION: 0x007EEDC0
bool Conversation::RunAction(const wchar_t* script, int scriptParameter, const wchar_t* plotGuid, int plotFlag, bool plotValue)
{
    g_clientExoApp->conversationParameter = scriptParameter;
    unsigned char amb = ambient;
    g_clientExoApp->conversationAmbient = amb;
    bool result = true;
    if (*script != L'\0') {
        std::wstring s(script);
        result = (g_pVirtualMachine->RunScript(&s, ownerId, 1, -1) != 0) & 1;
    }
    if (*plotGuid != L'\0') {
        CCPlayer* player = g_clientExoApp->player;
        if (player != 0) {
            CCParty* party = player->party;
            if (party != 0) {
                PlotManager* pm = party->plotManager;
                if (pm != 0) {
                    std::wstring g(plotGuid);
                    pm->SetPlotFlag(&g, plotFlag, plotValue != false, true, ownerId);
                    return result;
                }
            }
        }
        return false;
    }
    return result;
}
