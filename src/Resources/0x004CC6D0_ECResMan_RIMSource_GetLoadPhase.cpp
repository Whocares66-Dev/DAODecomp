// Candidate for 0x004CC6D0 ECResMan::RIMSource::GetLoadPhase. Check: python tools/daocheck.py <this file>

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
    int GetLoadPhase();
};
}

// FUNCTION: 0x004CC6D0
int ECResMan::RIMSource::GetLoadPhase()
{
    if (task != 0) {
        task->mutex.Lock(-1);
        int phase = loadPhase;
        task->mutex.Unlock();
        return phase;
    }
    return loadPhase;
}
