// The original translation unit of CNetLayerBufferPool + CNetLayerBufferPage (0x00A42E70..0x00A43750).

#include "PCH/CorePCH.h"
#include "CNetLayerBufferPool.h"
#include "CNetLayerBufferPage.h"
#include <string.h>

extern const unsigned int DAT_00B58DF4;

extern const unsigned int DAT_00B58DFC;

extern const unsigned int DAT_00B58E08;

// From src/Network/0x00A42E70_CNetLayerBufferPool_Lock.cpp
// FUNCTION: 0x00A42E70
int CNetLayerBufferPool::Lock()
{
    mutex.Lock(-1);
    return 1;
}

// FUNCTION: 0x00A42E90
int CNetLayerBufferPool::Unlock()
{
    mutex.Unlock();
    return 1;
}

__forceinline unsigned short MakeId(unsigned short page, unsigned short slot)
{
    page <<= 8;
    return page + slot;
}

// From src/Network/0x00A42EB0_CNetLayerBufferPool_GetFirstUsedId.cpp
// FUNCTION: 0x00A42EB0
unsigned short CNetLayerBufferPool::GetFirstUsedId(int noLock)
{
    if (noLock == 0)
    {
        Lock();
    }
    unsigned short id = 0xffff;
    if (usedCount != 0)
    {
        id = firstUsedId;
    }
    if (noLock == 0)
    {
        Unlock();
    }
    return id;
}

// From src/Network/0x00A42EF0_CNetLayerBufferPage_CNetLayerBufferPage.cpp
// FUNCTION: 0x00A42EF0
CNetLayerBufferPage::CNetLayerBufferPage()
{
    firstFreeSlot = 0;
    usedSlots = 0;
    unsigned int *p = refCounts;
    int n = 64;
    do
    {
        p[-64] = DAT_00B58DF4;
        *p = 0;
        p[64] = 0;
        ++p;
        --n;
    } while (n != 0);
    buffers = ::operator new(DAT_00B58E08 << 6);
}

// From src/Network/0x00A42F50_CNetLayerBufferPage_CNetLayerBufferPage.cpp
// FUNCTION: 0x00A42F50
CNetLayerBufferPage::~CNetLayerBufferPage()
{
    ::operator delete(buffers);
}

// FUNCTION: 0x00A42F60
unsigned char CNetLayerBufferPage::GetFirstFreeSlot()
{
    unsigned char s = firstFreeSlot;
    if (s >= 0x40)
    {
        return 0xff;
    }
    return s;
}

// FUNCTION: 0x00A42F70
unsigned char CNetLayerBufferPage::FindFirstUsedSlot()
{
    unsigned char s = 0;
    do
    {
        if (refCounts[s] > 0)
        {
            return s;
        }
        s = s + 1;
    } while (s < 0x40);
    return 0xff;
}

// FUNCTION: 0x00A42F90
unsigned int CNetLayerBufferPage::GetRefCount(unsigned char slot)
{
    if (slot < 0x40)
    {
        return refCounts[slot];
    }
    return 0;
}

// From src/Network/0x00A42FB0_CNetLayerBufferPage_ChangeRefCount.cpp
// FUNCTION: 0x00A42FB0
unsigned int CNetLayerBufferPage::ChangeRefCount(unsigned char slot, int delta)
{
    unsigned int uVar2;
    if (slot < 0x40)
    {
        unsigned int *count = &refCounts[slot];
        uVar2 = *count;
        unsigned int uVar1 = uVar2;
        if (delta < 0 && -delta > (int)uVar2)
        {
            uVar2 = 0;
        }
        else
        {
            uVar2 += delta;
            if ((int)uVar2 > (int)DAT_00B58DFC)
                uVar2 = DAT_00B58DFC;
        }
        *count = uVar2;
        if (uVar1 != 0)
        {
            if (uVar2 == 0)
            {
                --usedSlots;
                if (firstFreeSlot > slot)
                {
                    firstFreeSlot = slot;
                }
            }
        }
        else if (uVar2 != 0)
        {
            ++usedSlots;
            if (firstFreeSlot == slot)
            {
                do
                {
                    ++firstFreeSlot;
                    if (firstFreeSlot >= 0x40)
                    {
                        break;
                    }
                } while (refCounts[firstFreeSlot] != 0);
            }
        }
    }
    else
    {
        uVar2 = 0;
    }
    return uVar2;
}

// From src/Network/0x00A43040_CNetLayerBufferPage_GetBuffer.cpp
// FUNCTION: 0x00A43040
void *CNetLayerBufferPage::GetBuffer(unsigned char slot)
{
    if (slot < 0x40)
    {
        return (void *)((unsigned int)slot * DAT_00B58E08 + (unsigned int)buffers);
    }
    return 0;
}

// From src/Network/0x00A43060_CNetLayerBufferPage_GetSlot.cpp
// FUNCTION: 0x00A43060
int CNetLayerBufferPage::GetSlot(unsigned char slot, void **buffer, unsigned int *length, unsigned int *tag,
                                 unsigned char *next)
{
    int ok;
    if (slot < 0x40)
    {
        unsigned int s = slot;
        *buffer = (char *)buffers + (unsigned int)(slot * DAT_00B58E08);
        *length = sizes[s];
        *tag = endpointIds[s];
        ok = 1;
    }
    else
    {
        ok = 0;
    }
    unsigned int n = slot + 1;
    *next = 0xff;
    if (n < 0x40)
    {
        unsigned int *p = &refCounts[n];
        do
        {
            if (*next != 0xff)
                return ok;
            if (*p > 0)
                *next = (unsigned char)n;
            ++n;
            ++p;
        } while (n < 0x40);
    }
    return ok;
}

// From src/Network/0x00A430E0_CNetLayerBufferPage_SetData.cpp
// FUNCTION: 0x00A430E0
int CNetLayerBufferPage::SetData(unsigned char slot, const void *data, unsigned int size, unsigned int aux, int unused)
{
    if (slot < 0x40 && size <= DAT_00B58E08)
    {
        memcpy((char *)buffers + (unsigned int)slot * DAT_00B58E08, data, size);
        sizes[slot] = size;
        endpointIds[slot] = aux;
        return 1;
    }
    return 0;
}

// From src/Network/0x00A43140_CNetLayerBufferPool_CNetLayerBufferPool.cpp
// FUNCTION: 0x00A43140
CNetLayerBufferPool::CNetLayerBufferPool() : mutex(true, 0)
{
    usedCount = 0;
    peakUsedCount = 0;
    firstUsedId = 0xffff;
    for (int i = 0; i < 0x100; ++i)
    {
        pages[i] = 0;
    }
    pageCount = 1;
    peakPageCount = 1;
    pages[0] = new CNetLayerBufferPage();
    currentPage = 0;
}

// FUNCTION: 0x00A431F0
unsigned short CNetLayerBufferPool::AllocateId(int noLock)
{
    if (noLock == 0)
    {
        Lock();
    }
    if (currentPage < 0x100 && pages[currentPage] != 0)
    {
        unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
        if (slot != 0xff)
        {
            if (noLock == 0)
            {
                Unlock();
            }
            return (unsigned short)(((unsigned char)currentPage << 8) + slot);
        }
    }
    for (currentPage = 0; currentPage < 0x100; ++currentPage)
    {
        if (pages[currentPage] != 0)
        {
            unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
            if (slot != 0xff)
            {
                if (noLock == 0)
                {
                    Unlock();
                }
                return (unsigned short)(((unsigned char)currentPage << 8) + slot);
            }
        }
    }
    for (currentPage = 0; currentPage < 0x100; ++currentPage)
    {
        if (pages[currentPage] == 0)
        {
            pages[currentPage] = new CNetLayerBufferPage();
            if (pages[currentPage] != 0)
            {
                if (noLock == 0)
                {
                    Unlock();
                }
                return (unsigned short)((unsigned char)currentPage * 256);
            }
        }
    }
    if (noLock == 0)
    {
        Unlock();
    }
    return 0xffff;
}

// From src/Network/0x00A43370_CNetLayerBufferPool_SetData.cpp
// FUNCTION: 0x00A43370
int CNetLayerBufferPool::SetData(unsigned short id, const void *data, unsigned int size, unsigned int aux, int locked,
                                 int unused)
{
    if (unused == 0)
    {
        Lock();
    }
    if (pages[(unsigned char)(id >> 8)] != 0)
    {
        int r = pages[(unsigned char)(id >> 8)]->SetData((unsigned char)id, data, size, aux, locked);
        if (unused == 0)
        {
            Unlock();
        }
        return r;
    }
    if (unused == 0)
    {
        Unlock();
    }
    return 0;
}

// From src/Network/0x00A433E0_CNetLayerBufferPool_GetData.cpp
// FUNCTION: 0x00A433E0
int CNetLayerBufferPool::GetData(unsigned short id, void **outData, unsigned int *outSize, unsigned int *outAux,
                                 unsigned short *outNextId, int locked)
{
    unsigned char idPage = id >> 8;
    if (locked == 0)
    {
        Lock();
    }
    unsigned short *saved = outNextId;
    unsigned int page = idPage;
    *saved = 0xffff;
    int result;
    if (pages[page] != 0)
    {
        unsigned char nextSlot;
        result = pages[page]->GetSlot((unsigned char)id, outData, outSize, outAux, &nextSlot);
        if (nextSlot != 0xff)
        {
            *saved = MakeId(idPage, nextSlot);
            goto done;
        }
    }
    else
    {
        result = 0;
    }
    for (unsigned int i = page + 1; i < 0x100; i++)
    {
        if (pages[i] != 0)
        {
            unsigned char b = pages[i]->FindFirstUsedSlot();
            if (b != 0xff)
            {
                *saved = MakeId((unsigned char)i, b);
                goto done;
            }
        }
    }
    *saved = 0xffff;
done:
    if (locked == 0)
    {
        Unlock();
    }
    return result;
}

// From src/Network/0x00A434B0_CNetLayerBufferPool_GetBuffer.cpp
// FUNCTION: 0x00A434B0
void *CNetLayerBufferPool::GetBuffer(unsigned short id, int noLock)
{
    void *result;
    unsigned char hi = (unsigned char)(id >> 8);
    unsigned char lo = (unsigned char)id;
    if (noLock == 0)
    {
        Lock();
    }
    CNetLayerBufferPage *page = pages[hi];
    if (page != 0)
    {
        result = page->GetBuffer(lo);
    }
    else
    {
        result = 0;
    }
    if (noLock == 0)
    {
        Unlock();
    }
    return result;
}

// From src/Network/0x00A43500_CNetLayerBufferPool_ChangeRefCount.cpp
// FUNCTION: 0x00A43500
unsigned int CNetLayerBufferPool::ChangeRefCount(unsigned short id, int delta, int noLock)
{
    if (noLock == 0)
    {
        Lock();
    }
    int before;
    unsigned char pageIndex = (unsigned char)(id >> 8);
    volatile unsigned short *vid = &id;
    if (pages[pageIndex] != 0)
    {
        before = pages[pageIndex]->GetRefCount((unsigned char)id);
        delta = pages[pageIndex]->ChangeRefCount((unsigned char)id, delta);
        if (before != 0)
        {
            if (delta == 0)
            {
                usedCount--;
                CNetLayerBufferPage *pg = pages[pageIndex];
                unsigned char used = pg->usedSlots;
                if (used == 0)
                {
                    if (((unsigned char *)&id)[1] != used)
                    {
                        if (((unsigned int)pg - used) != 0)
                        {
                            pg->~CNetLayerBufferPage();
                            ::operator delete(pg);
                        }
                        pages[pageIndex] = 0;
                        pageCount--;
                    }
                    if (pageIndex == currentPage)
                    {
                        currentPage = 0xffffffff;
                        unsigned int i = 0;
                        CNetLayerBufferPage **pp = pages;
                        do
                        {
                            if (currentPage < 0x100)
                            {
                                break;
                            }
                            if (*pp != 0)
                            {
                                if ((*pp)->GetFirstFreeSlot() != 0xff)
                                {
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
                CNetLayerBufferPage **pp = pages;
                do
                {
                    if (firstUsedId != 0xffff)
                    {
                        break;
                    }
                    if (*pp != 0)
                    {
                        unsigned short s = (*pp)->FindFirstUsedSlot();
                        if (s != 0xff)
                        {
                            firstUsedId = (unsigned short)(((unsigned short)(unsigned char)i << 8) + s);
                        }
                    }
                    i++;
                    pp++;
                } while (i < 0x100);
            }
        }
        else
        {
            if (delta != 0)
            {
                usedCount++;
                if (peakUsedCount < usedCount)
                {
                    peakUsedCount = usedCount;
                }
                unsigned int key = *(volatile unsigned int *)&id;
                if (firstUsedId > (unsigned short)key)
                {
                    firstUsedId = (unsigned short)key;
                }
                if (pages[pageIndex]->usedSlots == 0x40 && pageIndex == currentPage)
                {
                    currentPage = 0xffffffff;
                    unsigned int newPage = 0xffffffff;
                    unsigned int i = 0;
                    CNetLayerBufferPage **pp = pages;
                    do
                    {
                        if (currentPage < 0x100)
                        {
                            break;
                        }
                        if (*pp == 0)
                        {
                            if (newPage == 0xffffffff)
                            {
                                newPage = i;
                            }
                        }
                        else
                        {
                            if ((*pp)->GetFirstFreeSlot() != 0xff)
                            {
                                currentPage = i;
                            }
                        }
                        i++;
                        pp++;
                    } while (i < 0x100);
                    if (currentPage == 0xffffffff && newPage != 0xffffffff)
                    {
                        CNetLayerBufferPage *pg = new CNetLayerBufferPage;
                        pages[newPage] = pg;
                        pageCount++;
                        if (peakPageCount < pageCount)
                        {
                            peakPageCount = pageCount;
                        }
                    }
                }
            }
        }
    }
    else
    {
        delta = 0;
    }
    if (noLock == 0)
    {
        Unlock();
    }
    return delta;
}

// From src/Network/0x00A43720_CNetLayerBufferPool_CNetLayerBufferPool.cpp
// FUNCTION: 0x00A43720
CNetLayerBufferPool::~CNetLayerBufferPool() throw()
{
    CNetLayerBufferPage **cur = pages;
    int n = 0x100;
    do
    {
        CNetLayerBufferPage *page = *cur;
        if (page != 0)
        {
            page->~CNetLayerBufferPage();
            ::operator delete(page);
        }
        ++cur;
        --n;
    } while (n != 0);
}

// From src/Network/0x00A43760_CNetLayerInternal_CNetLayerInternal.cpp
