#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
// The two verified headers carry incompatible, unused RootedFile declarations.
#define RootedFile CAIEventRootedFile
#include "CAIEvent.h"  // verified class header (tools/adopt.py)
#undef RootedFile
class AIEventList {
public:
    void** list;
    void* GetBackNode();
    CAIEvent* GetNodeValue(void* node);
    int InsertAfter(CAIEvent* node, void* at);
    int StepBack(void** pNode);
    int PushFront(CAIEvent* node);
};

namespace EC {

}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

class AIMaster {
public:
    int AddEventLater(int day, int time, int param_3, int param_4, int param_5, int param_6);
    char pad0[0x64];
    AIEventList eventQueue;
};

__forceinline int CompareEventTime(CAIEvent* ev, int day, int ms)
{
    return g_clientExoApp->worldTimer->CompareTimes(ev->dueDay, ev->dueMilliseconds, day, ms);
}

// FUNCTION: 0x0064A740
int AIMaster::AddEventLater(int day, int time, int param_3, int param_4, int param_5, int param_6)
{
    int inserted;
    CAIEvent* node = new CAIEvent();
    inserted = 0;
    node->dueDay = day;
    node->dueMilliseconds = time;
    node->callerId = param_3;
    node->targetId = param_4;
    node->kind = param_5;
    node->data = (void*)param_6;
    void* back = eventQueue.GetBackNode();
    if (back != 0) {
        do {
            if (inserted)
                break;
            CAIEvent* ev = eventQueue.GetNodeValue(back);
            int ms1 = ev->dueMilliseconds;
            int day1 = ev->dueDay;
            EC::WorldTimer* wt = g_clientExoApp->worldTimer;
            if (wt->CompareTimes(day1, ms1, day, time) == -1) {
                eventQueue.InsertAfter(node, back);
                inserted = 1;
            } else {
                eventQueue.StepBack(&back);
            }
        } while (back != 0);
    }
    if (!inserted) {
        eventQueue.PushFront(node);
    }
    return 1;
}
