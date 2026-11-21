#include "ECResMan/ReadRequest.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {

}

class Resource {
public:
    char pad0[0x24];
    void* request;  // +0x24
    void* GetReadRequest();
};

// FUNCTION: 0x004BE8E0
void* Resource::GetReadRequest() {
    if (request == 0) {
        request = new ECResMan::ReadRequest(this);
    }
    return request;
}
