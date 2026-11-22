// Candidate for 0x005BE270 FMODFileHandle::~FMODFileHandle.

#include "Resources.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
class Semaphore {
public:
    ~Semaphore();
};
}

class FMODFileHandle {
public:
    ~FMODFileHandle();
    int unk0;
    Resources unk4;
    char pad8[0x8];
    Multithreading::Semaphore sem10;
};

// FUNCTION: 0x005BE270
FMODFileHandle::~FMODFileHandle() {
}
