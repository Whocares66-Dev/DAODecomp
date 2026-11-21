#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "CNetLayerBufferPage.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECMemory {
void operator_delete(void* p);
}



class CNetLayerBufferPool {
public:
    ~CNetLayerBufferPool() throw();
private:
    int pad0[6];
    CNetLayerBufferPage* pages[256];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A43720
CNetLayerBufferPool::~CNetLayerBufferPool() throw() {
    CNetLayerBufferPage** cur = pages;
    int n = 0x100;
    do {
        CNetLayerBufferPage* page = *cur;
        if (page != 0) {
            page->~CNetLayerBufferPage();
            ECMemory::operator_delete(page);
        }
        ++cur;
        --n;
    } while (n != 0);
}
