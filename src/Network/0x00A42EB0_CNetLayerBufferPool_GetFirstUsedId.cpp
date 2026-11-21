#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class CNetLayerBufferPool {
public:
    unsigned short GetFirstUsedId(int noLock);
    int Lock();
    int Unlock();
private:
    unsigned short firstUsedId;
    unsigned short unk2;
    int unk4;
    int usedCount;
    int pad0[0x100];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A42EB0
unsigned short CNetLayerBufferPool::GetFirstUsedId(int noLock) {
    if (noLock == 0) {
        Lock();
    }
    unsigned short id = 0xffff;
    if (usedCount != 0) {
        id = firstUsedId;
    }
    if (noLock == 0) {
        Unlock();
    }
    return id;
}
