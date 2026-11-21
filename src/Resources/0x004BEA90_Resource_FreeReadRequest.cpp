// Candidate for 0x004BEA90 Resource::FreeReadRequest. Check: python tools/daocheck.py <this file>

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECMemory {
void operator_delete(void* p);
}

class ReadRequest {
public:
    int unk0;
    int unk4;
    Multithreading::Mutex mutex;  // +0x8
};

class Resource {
public:
    char pad0[0x24];
    ReadRequest* request;  // +0x24
    void FreeReadRequest();
};

// FUNCTION: 0x004BEA90
void Resource::FreeReadRequest() {
    ReadRequest* req = request;
    request = 0;
    req->mutex.Unlock();
    if (req != 0) {
        req->mutex.~Mutex();
        ECMemory::operator_delete(req);
    }
}
