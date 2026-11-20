namespace EC {
class WorldTimer {
public:
    int CompareTimes(int day1, int ms1, int day2, int ms2);
};
}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

class CAIEvent {
public:
    CAIEvent();
    int CompareTime(int day, int ms)
    {
        return g_clientExoApp->worldTimer->CompareTimes(f4, f8, day, ms);
    }
    int unk0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
};

class AIEventList {
public:
    void* GetFrontNode();
    void* GetNodeValue(void* node);
    void InsertBefore(void* node, void* before);
    void StepForward(void** iterator);
    void PushBack(void* node);
};

class AIMaster {
public:
    int AddEventNow(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
    char pad0[0x64];
    AIEventList eventQueue;
};

// FUNCTION: 0x0064A630
int AIMaster::AddEventNow(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    CAIEvent* node = new CAIEvent();
    node->f4 = param_1;
    node->f8 = param_2;
    node->fC = param_3;
    node->f10 = param_4;
    node->f14 = param_5;
    node->f18 = param_6;
    int found = 0;
    void* it = eventQueue.GetFrontNode();
    while (it != 0 && !found) {
        int* pv = (int*)eventQueue.GetNodeValue(it);
        int b = pv[2];
        int a = pv[1];
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        if (wt->CompareTimes(a, b, param_1, param_2) == 1) {
            eventQueue.InsertBefore(node, it);
            found = 1;
        } else {
            eventQueue.StepForward(&it);
        }
    }
    if (!found)
        eventQueue.PushBack(node);
    return 1;
}
