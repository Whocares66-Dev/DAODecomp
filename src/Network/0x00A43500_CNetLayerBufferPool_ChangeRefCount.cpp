// Candidate for 0x00A43500 CNetLayerBufferPool::ChangeRefCount.

#include "CNetLayerBufferPage.h"
void operator delete(void*);

// clobber stand-ins (matched bodies, not annotated)
unsigned char CNetLayerBufferPage::GetFirstFreeSlot() {
    unsigned char s = firstFreeSlot;
    if (s >= 0x40) {
        return 0xff;
    }
    return s;
}

unsigned char CNetLayerBufferPage::FindFirstUsedSlot() {
    unsigned char s = 0;
    do {
        if (refCounts[s] > 0) {
            return s;
        }
        s = s + 1;
    } while (s < 0x40);
    return 0xff;
}

unsigned int CNetLayerBufferPage::GetRefCount(unsigned char slot) {
    if (slot < 0x40) {
        return refCounts[slot];
    }
    return 0;
}

class CNetLayerBufferPool {
public:
    int Lock();
    int Unlock();
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
private:
    unsigned short firstUsedId;
    unsigned short unk2;
    unsigned int currentPage;
    unsigned int usedCount;
    unsigned int peakUsedCount;
    unsigned int pageCount;
    unsigned int peakPageCount;
    CNetLayerBufferPage* pages[256];
};

// FUNCTION: 0x00A43500
unsigned int CNetLayerBufferPool::ChangeRefCount(unsigned short id, int delta, int noLock) {
    if (noLock == 0) {
        Lock();
    }
    int before;
    unsigned char pageIndex = (unsigned char)(id >> 8);
    volatile unsigned short* vid = &id;
    if (pages[pageIndex] != 0) {
        before = pages[pageIndex]->GetRefCount((unsigned char)id);
        delta = pages[pageIndex]->ChangeRefCount((unsigned char)id, delta);
        if (before != 0) {
            if (delta == 0) {
                usedCount--;
                CNetLayerBufferPage* pg = pages[pageIndex];
                unsigned char used = pg->usedSlots;
                if (used == 0) {
                    if (((unsigned char*)&id)[1] != used) {
                        if (((unsigned int)pg - used) != 0) { pg->~CNetLayerBufferPage(); ::operator delete(pg); }
                        pages[pageIndex] = 0;
                        pageCount--;
                    }
                    if (pageIndex == currentPage) {
                        currentPage = 0xffffffff;
                        unsigned int i = 0;
                        CNetLayerBufferPage** pp = pages;
                        do {
                            if (currentPage < 0x100) {
                                break;
                            }
                            if (*pp != 0) {
                                if ((*pp)->GetFirstFreeSlot() != 0xff) {
                                    currentPage = i;
                                }
                            }
                            i++;
                            pp++;
                        } while (i < 0x100);
                    }
                }
                unsigned int i = 0;
                firstUsedId = 0xffff;
                CNetLayerBufferPage** pp = pages;
                do {
                    if (firstUsedId != 0xffff) {
                        break;
                    }
                    if (*pp != 0) {
                        unsigned short s = (*pp)->FindFirstUsedSlot();
                        if (s != 0xff) {
                            firstUsedId = (unsigned short)(((unsigned short)(unsigned char)i << 8) + s);
                        }
                    }
                    i++;
                    pp++;
                } while (i < 0x100);
            }
        } else {
            if (delta != 0) {
                usedCount++;
                if (peakUsedCount < usedCount) {
                    peakUsedCount = usedCount;
                }
                unsigned int key = *(volatile unsigned int*)&id;
                if (firstUsedId > (unsigned short)key) {
                    firstUsedId = (unsigned short)key;
                }
                if (pages[pageIndex]->usedSlots == 0x40 && pageIndex == currentPage) {
                    currentPage = 0xffffffff;
                    unsigned int newPage = 0xffffffff;
                    unsigned int i = 0;
                    CNetLayerBufferPage** pp = pages;
                    do {
                        if (currentPage < 0x100) {
                            break;
                        }
                        if (*pp == 0) {
                            if (newPage == 0xffffffff) {
                                newPage = i;
                            }
                        } else {
                            if ((*pp)->GetFirstFreeSlot() != 0xff) {
                                currentPage = i;
                            }
                        }
                        i++;
                        pp++;
                    } while (i < 0x100);
                    if (currentPage == 0xffffffff && newPage != 0xffffffff) {
                        CNetLayerBufferPage* pg = new CNetLayerBufferPage;
                        pages[newPage] = pg;
                        pageCount++;
                        if (peakPageCount < pageCount) {
                            peakPageCount = pageCount;
                        }
                    }
                }
            }
        }
    } else {
        delta = 0;
    }
    if (noLock == 0) {
        Unlock();
    }
    return delta;
}
