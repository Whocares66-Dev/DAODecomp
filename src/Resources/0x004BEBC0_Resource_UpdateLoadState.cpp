#include <windows.h>
#include "Multithreading/Mutex.h"
// ReadRequest carries an older, layout-only Mutex declaration.
#define Mutex ReadRequestMutex
#include "ECResMan/ReadRequest.h"
#undef Mutex
// Add the known operation while retaining the header's opaque storage layout.
#define pad1C pad1C[0x38 - 0x1c]; void FreeReadRequest(); typedef char ResourcePadding
#include "ECResMan/ResourceSource.h"
#undef pad1C
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

namespace ECResMan {
class RIMSource {
public:
    void Pump();
};
}

extern int g_streamingThreadId;

// FUNCTION: 0x004BEBC0
int Resource::UpdateLoadState() {
    ECResMan::ResourceSource*& source = *(ECResMan::ResourceSource**)((char*)this + 0x1c);
    ECResMan::ReadRequest*& request = *(ECResMan::ReadRequest**)((char*)this + 0x24);
    int& state = *(int*)((char*)this + 0x34);
    if (state == 1) {
    ECResMan::ResourceSource* this_00 = source;
    if (this_00->Lock(false)) {
        if (request != 0) {
            if (((Multithreading::Mutex*)&request->mutex)->Lock(0)) {
                switch (request->unk4) {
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
                    ((Multithreading::Mutex*)&request->mutex)->Unlock();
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
