// Candidate for 0x0064A230 ClientAIMaster::AddEventDeltaTime.

namespace EC {
class WorldTimer {
public:
    void WorldTime(int* day, int* ms);
    int AddTime(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
};
}

class CClientExoApp_data_stub {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

class CClientExoApp {
public:
    CClientExoApp_data_stub CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class ClientAIMaster {
public:
    int AddEventNow(int day, int time, int caller, int target, int kind, void* state);
    int AddEventLater(int day, int time, int caller, int target, int kind, void* state);
    int AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void* state);
};

// FUNCTION: 0x0064A230
int ClientAIMaster::AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void* state)
{
    int local_4;
    int local_8;
    int local_c;
    int local_10;
    g_clientExoApp->CClientExoApp_data.worldTimer->WorldTime(&local_4, &local_8);
    EC::WorldTimer* timer = g_clientExoApp->CClientExoApp_data.worldTimer;
    int iVar1 = timer->AddTime(local_4, local_8, days, ms, &local_c, &local_10);
    if (iVar1 == 0) {
        if ((unsigned)ms > 0) {
            return AddEventLater(local_c, local_10, caller, target, kind, state);
        }
        return AddEventNow(local_c, local_10, caller, target, kind, state);
    }
    return 0;
}
