// Candidate for 0x0064A850 AIMaster::EventPending. Check: python tools/daocheck.py <this file>

class AIEventList {
public:
    int IsEmpty();
    void* GetFrontValue();
};

namespace EC {
class WorldTimer {
public:
    int CompareTimes(int a, int b, int c, int d);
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
    int EventPending(int param_1, int param_2);
    char pad0[0x64];
    AIEventList eventQueue;
};

// FUNCTION: 0x0064A850
int AIMaster::EventPending(int param_1, int param_2)
{
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    int* pv = (int*)eventQueue.GetFrontValue();
    int b = pv[2];
    int a = pv[1];
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    int r = wt->CompareTimes(a, b, param_1, param_2);
    return r <= 0;
}
