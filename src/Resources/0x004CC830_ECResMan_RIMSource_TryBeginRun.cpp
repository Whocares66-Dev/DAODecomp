namespace Multithreading {
class Mutex {
public:
    int pad[1];
    bool Lock(int timeout);
    bool Unlock();
    ~Mutex();
};
}

void operator_delete(void* p);

namespace ECResMan {
struct TaskData {
    int unk0;
    int state;
    Multithreading::Mutex mutex;
};

class RIMSource {
public:
    bool TryBeginRun(unsigned int* status);
    void SetLoadPhase(int phase);

    char pad0[0xd8];
    TaskData* task;
    int pad1[(0xfc - 0xdc) / 4];
    int unkFC;
    unsigned char pad2[0x10f - 0x100];
    unsigned char unk10F;
};
}

// FUNCTION: 0x004CC830
bool ECResMan::RIMSource::TryBeginRun(unsigned int* status)
{
    bool ok = true;
    unsigned int code = 0;
    if (task != 0) {
        task->mutex.Lock(-1);
        code = task->state;
        if (unk10F == 0 && unkFC == 2) {
            code = 3;
            task->state = 3;
            ok = false;
        } else if (unk10F == 0 && unkFC != 2) {
            unk10F = 1;
            task->state = 2;
            code = 2;
        } else {
            ok = false;
        }
        task->mutex.Unlock();
        if (ok == true && code == 4) {
            TaskData* p = task;
            if (p != 0) {
                p->mutex.~Mutex();
                operator_delete(p);
            }
            task = 0;
            SetLoadPhase(3);
        }
    }
    *status = code;
    return ok;
}
