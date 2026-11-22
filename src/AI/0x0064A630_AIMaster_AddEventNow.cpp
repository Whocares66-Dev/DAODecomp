#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
// The verified headers carry incompatible auxiliary RootedFile declarations.
#define RootedFile CAIEventRootedFile
#include "CAIEvent.h"  // verified class header (tools/adopt.py)
#undef RootedFile
namespace EC {

}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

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
    node->dueDay = param_1;
    node->dueMilliseconds = param_2;
    node->callerId = param_3;
    node->targetId = param_4;
    node->kind = param_5;
    node->data = (void*)param_6;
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
