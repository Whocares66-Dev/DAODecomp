namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int spinCount);
};
}

namespace ECResMan {
class ReadRequest {
public:
    ReadRequest(void* resource);
    void* resource;               // +0
    int unk4;                     // +4
    Multithreading::Mutex mutex;  // +8
    int pad[7];                   // rest of the 0x28-byte object
};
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
