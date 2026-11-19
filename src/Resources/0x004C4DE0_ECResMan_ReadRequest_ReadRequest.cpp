// Candidate for 0x004C4DE0 ECResMan::ReadRequest::ReadRequest.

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
    int pad[6];                   // rest of the 0x28-byte object
};
}

// FUNCTION: 0x004C4DE0
ECResMan::ReadRequest::ReadRequest(void* resource)
    : mutex(true, 9)
{
    this->resource = resource;
    this->unk4 = 0;
}
