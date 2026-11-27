#include "CNetLayerBufferPool.h"

unsigned char CNetLayerBufferPage::GetFirstFreeSlot() {
    unsigned char s = firstFreeSlot;
    if (s >= 0x40) {
        return 0xff;
    }
    return s;
}

// FUNCTION: 0x00A431F0
unsigned short CNetLayerBufferPool::AllocateId(int noLock) {
    if (noLock == 0) {
        Lock();
    }
    if (currentPage < 0x100 && pages[currentPage] != 0) {
        unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
        if (slot != 0xff) {
            if (noLock == 0) {
                Unlock();
            }
            return (unsigned short)(((unsigned char)currentPage << 8) + slot);
        }
    }
    for (currentPage = 0; currentPage < 0x100; ++currentPage) {
        if (pages[currentPage] != 0) {
            unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
            if (slot != 0xff) {
                if (noLock == 0) {
                    Unlock();
                }
                return (unsigned short)(((unsigned char)currentPage << 8) + slot);
            }
        }
    }
    for (currentPage = 0; currentPage < 0x100; ++currentPage) {
        if (pages[currentPage] == 0) {
            pages[currentPage] = new CNetLayerBufferPage();
            if (pages[currentPage] != 0) {
                if (noLock == 0) {
                    Unlock();
                }
                return (unsigned short)((unsigned char)currentPage * 256);
            }
        }
    }
    if (noLock == 0) {
        Unlock();
    }
    return 0xffff;
}
