// Candidate for 0x0064ACE0 AIMaster::AddEventDeltaTime.

namespace EC {
class WorldTimer {
public:
    void WorldTime(int* day, int* ms);
    int AddTime(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
};
}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
    int AddEventNow(int a, int b, int c, int d, int e, int f);
    int AddEventLater(int a, int b, int c, int d, int e, int f);
};

// FUNCTION: 0x0064ACE0
int AIMaster::AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6)
{
    int outMs;
    int outDay;
    int curMs;
    int curDay;
    g_clientExoApp->worldTimer->WorldTime(&curDay, &curMs);
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    if (wt->AddTime(curDay, curMs, days, ms, &outDay, &outMs) == 0) {
        if ((unsigned)ms > 0u) {
            return AddEventLater(outDay, outMs, a3, a4, a5, a6);
        }
        return AddEventNow(outDay, outMs, a3, a4, a5, a6);
    }
    return 0;
}
