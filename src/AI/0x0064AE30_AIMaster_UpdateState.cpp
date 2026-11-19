// Candidate for 0x0064AE30 AIMaster::UpdateState. Check: python tools/daocheck.py <this file>

class AIEventList {
public:
    unsigned int GetCount();
};

class AIEvent;

class AIMaster {
public:
    void UpdateState(int param_1, int param_2, unsigned char param_3);
    int EventPending(int param_1, int param_2);
    void* PopEvent();
    void ProcessEvent(AIEvent** ev);
    char pad0[0x64];
    AIEventList eventQueue;
};

namespace Clock {
unsigned __int64 Microseconds();
}

// FUNCTION: 0x0064AE30
void AIMaster::UpdateState(int param_1, int param_2, unsigned char param_3)
{
    static unsigned int s_unboundedQueueLength;
    static unsigned int s_eventsPerBudgetStep;
    static int s_budgetMicrosecondsPerStep;
    bool bVar1 = true;
    if (param_3 != 0) {
        unsigned int c = eventQueue.GetCount();
        param_3 = 0;
        if (c > s_unboundedQueueLength) {
            param_3 = bVar1;
        }
    } else {
        param_3 = bVar1;
    }
    unsigned __int64 budget = (eventQueue.GetCount() / s_eventsPerBudgetStep) * s_budgetMicrosecondsPerStep + 1000U;
    unsigned __int64 start = Clock::Microseconds();
    int iVar4 = EventPending(param_1, param_2);
    if (iVar4 == 0) {
        return;
    }
    do {
        if (!param_3 && !bVar1) {
            unsigned __int64 elapsed = Clock::Microseconds() - start;
            if (elapsed > budget) {
                return;
            }
        }
        void* ev = PopEvent();
        ProcessEvent((AIEvent**)&ev);
        bVar1 = false;
        iVar4 = EventPending(param_1, param_2);
    } while (iVar4 != 0);
}
