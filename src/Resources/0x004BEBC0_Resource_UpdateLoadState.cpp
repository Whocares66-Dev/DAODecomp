#include <windows.h>
#include "Multithreading/Mutex.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

namespace ECResMan {
class ResourceSource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int GetSortRank();
    bool Lock(bool block);
    bool Unlock();
    char pad0[0x68 - 4];
    bool closed;
};

class RIMSource {
public:
    void Pump();
};

class ReadRequest {
public:
    void* resource;
    int type;
    Multithreading::Mutex mutex;
    int pad[7];
};
}

extern int g_streamingThreadId;

class Resource {
public:
    char pad0[0x1c];
    ECResMan::ResourceSource* source;  // +0x1C
    int unk20;                         // +0x20
    ECResMan::ReadRequest* request;    // +0x24
    int pad1[3];                       // +0x28
    int state;                         // +0x34
    void FreeReadRequest();
    int UpdateLoadState();
};

// FUNCTION: 0x004BEBC0
int Resource::UpdateLoadState() {
    if (state == 1) {
    ECResMan::ResourceSource* this_00 = source;
    if (this_00->Lock(false)) {
        if (request != 0) {
            if (request->mutex.Lock(0)) {
                switch (request->type) {
                case 3:
                    state = 2;
                    FreeReadRequest();
                    break;
                case 1:
                case 2:
                    state = 1;
                    break;
                case 5:
                    state = 3;
                    FreeReadRequest();
                    break;
                case 0:
                case 4:
                    state = 0;
                    break;
                }
                if (request != 0) {
                    request->mutex.Unlock();
                    this_00->Unlock();
                    return state;
                }
            }
        } else {
            if (this_00->GetSortRank() == 2 && !this_00->closed) {
                if (g_streamingThreadId == -1 ||
                    Multithreading::GetCurrentThreadId() == (unsigned int)g_streamingThreadId) {
                    ((ECResMan::RIMSource*)source)->Pump();
                    this_00->Unlock();
                    return state;
                }
            } else {
                state = 0;
            }
        }
        this_00->Unlock();
    }
    int r=state; _ReadWriteBarrier(); return r;
    }
    return *(volatile int*)&state;
}
