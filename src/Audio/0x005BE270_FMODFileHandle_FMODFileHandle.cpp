// Candidate for 0x005BE270 FMODFileHandle::~FMODFileHandle.

namespace Multithreading {
class Semaphore {
public:
    ~Semaphore();
};
}

class Resources {
public:
    ~Resources();
};

class FMODFileHandle {
public:
    ~FMODFileHandle();
    int unk0;
    Resources unk4;
    char pad5[0xb];
    Multithreading::Semaphore sem10;
};

// FUNCTION: 0x005BE270
FMODFileHandle::~FMODFileHandle() {
}
