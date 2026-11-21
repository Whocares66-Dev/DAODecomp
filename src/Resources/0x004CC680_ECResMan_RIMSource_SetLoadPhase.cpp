#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
struct TaskData {
    int unk0;
    int unk4;
    Multithreading::Mutex mutex;
};

struct RIMSource {
    int pad0[0xd8 / 4];
    TaskData* task;
    int pad1[(0xfc - 0xd8 - 4) / 4];
    int loadPhase;
    void SetLoadPhase(int phase);
};
}

// FUNCTION: 0x004CC680
void ECResMan::RIMSource::SetLoadPhase(int phase)
{
    if (task != 0) {
        task->mutex.Lock(-1);
        loadPhase = phase;
        task->mutex.Unlock();
        return;
    }
    loadPhase = phase;
}
