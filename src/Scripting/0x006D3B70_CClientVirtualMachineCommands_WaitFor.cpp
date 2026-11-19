namespace EC {
class WorldTimer {
public:
    int SecondsToDays(float seconds);
    int SecondsToDayMilliseconds(float seconds);
};
}

class ClientAIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void* state);
};

class CClientExoApp {
public:
    int pad0[0x31];
    ClientAIMaster* clientAIMaster;   // +0xC4
    int pad1[3];
    EC::WorldTimer* worldTimer;       // +0xD4
    EC::WorldTimer* GetWorldTimer() { return worldTimer; }
};

extern CClientExoApp* g_clientExoApp;

class CClientVirtualMachineCommands {
public:
    virtual int WaitFor(void* state, float seconds);
    int pad;
    int selfId;
    int Days(float s);
    int Ms(float s);
};

// FUNCTION: 0x006D3B70
int CClientVirtualMachineCommands::WaitFor(void* state, float seconds)
{
    int days = g_clientExoApp->GetWorldTimer()->SecondsToDays(seconds);
    int ms = g_clientExoApp->GetWorldTimer()->SecondsToDayMilliseconds(seconds);
    int caller = selfId;
    g_clientExoApp->clientAIMaster->AddEventDeltaTime(days, ms, caller, caller, 0x1c, state);
    return 1;
}
