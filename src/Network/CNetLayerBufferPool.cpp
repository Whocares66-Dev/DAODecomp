// The original translation unit of CNetLayerBufferPool + CNetLayerBufferPage (0x00A42E70..0x00A43750).

#include "PCH/CorePCH.h"
#include "CNetLayerBufferPool.h"
#include "CNetLayerBufferPage.h"
#include <string.h>

extern const unsigned int DAT_00B58DF4; // Default endpoint ID
extern const unsigned int DAT_00B58DFC; // Maximum reference count
extern const unsigned int DAT_00B58E08; // Buffer size in bytes

static const int kSlotsPerPage = 64;
static const int kMaxPages = 256;
static const unsigned char kNoSlot = 0xff;
static const unsigned short kNoId = 0xffff;
static const unsigned int kNoPage = 0xffffffff;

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

inline unsigned short MakeId(unsigned short page, unsigned short slot)
{
    page <<= 8;
    return page + slot;
}

// FUNCTION: 0x00A42EB0
unsigned short CNetLayerBufferPool::GetFirstUsedId(int noLock)
{
    if (noLock == 0)
        Lock();
    unsigned short id = kNoId;
    if (usedCount != 0)
        id = firstUsedId;
    if (noLock == 0)
        Unlock();
    return id;
}

// FUNCTION: 0x00A42EF0
CNetLayerBufferPage::CNetLayerBufferPage()
{
    firstFreeSlot = 0;
    usedSlots = 0;
    for (int i = 0; i < kSlotsPerPage; ++i)
    {
        endpointIds[i] = DAT_00B58DF4;
        refCounts[i] = 0;
        sizes[i] = 0;
    }
    buffers = new char[DAT_00B58E08 * kSlotsPerPage];
}

// FUNCTION: 0x00A42F50
CNetLayerBufferPage::~CNetLayerBufferPage()
{
    delete[] buffers;
}

// FUNCTION: 0x00A42F60
unsigned char CNetLayerBufferPage::GetFirstFreeSlot()
{
    if (firstFreeSlot >= kSlotsPerPage)
        return kNoSlot;
    return firstFreeSlot;
}

// FUNCTION: 0x00A42F70
unsigned char CNetLayerBufferPage::FindFirstUsedSlot()
{
    for (unsigned char slot = 0; slot < kSlotsPerPage; ++slot)
    {
        if (refCounts[slot] > 0)
            return slot;
    }
    return kNoSlot;
}

// FUNCTION: 0x00A42F90
unsigned int CNetLayerBufferPage::GetRefCount(unsigned char slot)
{
    return slot < kSlotsPerPage ? refCounts[slot] : 0;
}

// FUNCTION: 0x00A42FB0
unsigned int CNetLayerBufferPage::ChangeRefCount(unsigned char slot, int delta)
{
    unsigned int count;
    if (slot < kSlotsPerPage)
    {
        count = refCounts[slot];
        int previous = count;
        if (delta < 0 && -delta > previous)
        {
            count = 0;
        }
        else
        {
            count += delta;
            if (static_cast<int>(count) > static_cast<int>(DAT_00B58DFC))
                count = DAT_00B58DFC;
        }
        refCounts[slot] = count;
        if (previous != 0)
        {
            if (count == 0)
            {
                --usedSlots;
                if (firstFreeSlot > slot)
                {
                    firstFreeSlot = slot;
                }
            }
        }
        else if (count != 0)
        {
            ++usedSlots;
            if (firstFreeSlot == slot)
            {
                do
                    ++firstFreeSlot;
                while (firstFreeSlot < kSlotsPerPage && refCounts[firstFreeSlot] != 0);
            }
        }
    }
    else
    {
        count = 0;
    }
    return count;
}

// FUNCTION: 0x00A43040
void *CNetLayerBufferPage::GetBuffer(unsigned char slot)
{
    return slot < kSlotsPerPage ? buffers + slot * DAT_00B58E08 : 0;
}

// FUNCTION: 0x00A43060
int CNetLayerBufferPage::GetSlot(unsigned char slot, void **buffer, unsigned int *length, unsigned int *tag,
                                 unsigned char *next)
{
    int ok;
    if (slot < kSlotsPerPage)
    {
        *buffer = buffers + slot * DAT_00B58E08;
        *length = sizes[slot];
        *tag = endpointIds[slot];
        ok = 1;
    }
    else
    {
        ok = 0;
    }
    *next = kNoSlot;
    for (unsigned int i = slot + 1; i < kSlotsPerPage && *next == kNoSlot; ++i)
    {
        if (refCounts[i] > 0)
            *next = i;
    }
    return ok;
}

// FUNCTION: 0x00A430E0
int CNetLayerBufferPage::SetData(unsigned char slot, const void *data, unsigned int size, unsigned int aux, int unused)
{
    if (slot < kSlotsPerPage && size <= DAT_00B58E08)
    {
        memcpy(buffers + slot * DAT_00B58E08, data, size);
        sizes[slot] = size;
        endpointIds[slot] = aux;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A43140
CNetLayerBufferPool::CNetLayerBufferPool() : mutex(true, 0)
{
    usedCount = 0;
    peakUsedCount = 0;
    firstUsedId = kNoId;
    for (int i = 0; i < kMaxPages; ++i)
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
        Lock();
    if (currentPage < kMaxPages && pages[currentPage] != 0)
    {
        unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
        if (slot != kNoSlot)
        {
            if (noLock == 0)
                Unlock();
            unsigned char page = currentPage;
            return (page << 8) + slot;
        }
    }
    for (currentPage = 0; currentPage < kMaxPages; ++currentPage)
    {
        if (pages[currentPage] != 0)
        {
            unsigned char slot = pages[currentPage]->GetFirstFreeSlot();
            if (slot != kNoSlot)
            {
                if (noLock == 0)
                    Unlock();
                unsigned char page = currentPage;
                return (page << 8) + slot;
            }
        }
    }
    for (currentPage = 0; currentPage < kMaxPages; ++currentPage)
    {
        if (pages[currentPage] == 0)
        {
            pages[currentPage] = new CNetLayerBufferPage();
            if (pages[currentPage] != 0)
            {
                if (noLock == 0)
                    Unlock();
                unsigned char page = currentPage;
                return page * 0x100;
            }
        }
    }
    if (noLock == 0)
        Unlock();
    return kNoId;
}

// FUNCTION: 0x00A43370
int CNetLayerBufferPool::SetData(unsigned short id, const void *data, unsigned int size, unsigned int aux, int unused,
                                 int noLock)
{
    if (noLock == 0)
        Lock();
    unsigned char pageIndex = id >> 8;
    if (pages[pageIndex] != 0)
    {
        int result = pages[pageIndex]->SetData(id & 0xff, data, size, aux, unused);
        if (noLock == 0)
            Unlock();
        return result;
    }
    if (noLock == 0)
        Unlock();
    return 0;
}

// FUNCTION: 0x00A433E0
int CNetLayerBufferPool::GetData(unsigned short id, void **outData, unsigned int *outSize, unsigned int *outAux,
                                 unsigned short *outNextId, int locked)
{
    unsigned char page = id >> 8;
    if (locked == 0)
        Lock();
    *outNextId = kNoId;
    int result;
    bool found = false;
    if (pages[page] != 0)
    {
        unsigned char nextSlot;
        result = pages[page]->GetSlot(id & 0xff, outData, outSize, outAux, &nextSlot);
        if (nextSlot != kNoSlot)
        {
            *outNextId = MakeId(page, nextSlot);
            found = true;
        }
    }
    else
    {
        result = 0;
    }
    if (!found)
    {
        for (unsigned int i = page + 1; i < kMaxPages; i++)
        {
            if (pages[i] != 0)
            {
                unsigned char slot = pages[i]->FindFirstUsedSlot();
                if (slot != kNoSlot)
                {
                    unsigned char nextPage = i;
                    *outNextId = MakeId(nextPage, slot);
                    found = true;
                    break;
                }
            }
        }
        if (!found)
            *outNextId = kNoId;
    }
    if (locked == 0)
        Unlock();
    return result;
}

// FUNCTION: 0x00A434B0
void *CNetLayerBufferPool::GetBuffer(unsigned short id, int noLock)
{
    unsigned char pageIndex = id >> 8;
    unsigned char slot = id & 0xff;
    if (noLock == 0)
        Lock();
    CNetLayerBufferPage *page = pages[pageIndex];
    void *result = page ? page->GetBuffer(slot) : 0;
    if (noLock == 0)
        Unlock();
    return result;
}

// FUNCTION: 0x00A43500
unsigned int CNetLayerBufferPool::ChangeRefCount(unsigned short id, int delta, int noLock)
{
    if (noLock == 0)
        Lock();
    unsigned int result;
    unsigned char pageIndex = id >> 8;
    unsigned char slotIndex = id & 0xff;
    if (pages[pageIndex] != 0)
    {
        unsigned int before = pages[pageIndex]->GetRefCount(slotIndex);
        result = pages[pageIndex]->ChangeRefCount(slotIndex, delta);
        if (before != 0)
        {
            if (result == 0)
            {
                usedCount--;
                unsigned char usedSlots = pages[pageIndex]->usedSlots;
                if (usedSlots == 0)
                {
                    // Keep page zero allocated. VC8 compares against the zero already in AL.
                    if (pageIndex != usedSlots)
                    {
                        delete pages[pageIndex];
                        pages[pageIndex] = 0;
                        pageCount--;
                    }
                    if (pageIndex == currentPage)
                    {
                        currentPage = kNoPage;
                        for (unsigned int i = 0; i < kMaxPages && currentPage >= kMaxPages; ++i)
                        {
                            if (pages[i] != 0 && pages[i]->GetFirstFreeSlot() != kNoSlot)
                                currentPage = i;
                        }
                    }
                }
                unsigned int i = 0;
                firstUsedId = kNoId;
                for (; i < kMaxPages && firstUsedId == kNoId; ++i)
                {
                    if (pages[i] != 0)
                    {
                        unsigned short slot = pages[i]->FindFirstUsedSlot();
                        if (slot != kNoSlot)
                        {
                            unsigned char usedPage = i;
                            firstUsedId = MakeId(usedPage, slot);
                        }
                    }
                }
            }
        }
        else if (result != 0)
        {
            usedCount++;
            if (peakUsedCount < usedCount)
            {
                peakUsedCount = usedCount;
            }
            if (firstUsedId > id)
            {
                firstUsedId = id;
            }
            if (pages[pageIndex]->usedSlots == kSlotsPerPage && pageIndex == currentPage)
            {
                currentPage = kNoPage;
                unsigned int newPage = kNoPage;
                for (unsigned int i = 0; i < kMaxPages && currentPage >= kMaxPages; ++i)
                {
                    if (pages[i] == 0)
                    {
                        if (newPage == kNoPage)
                            newPage = i;
                    }
                    else if (pages[i]->GetFirstFreeSlot() != kNoSlot)
                        currentPage = i;
                }
                if (currentPage == kNoPage && newPage != kNoPage)
                {
                    pages[newPage] = new CNetLayerBufferPage;
                    pageCount++;
                    if (peakPageCount < pageCount)
                    {
                        peakPageCount = pageCount;
                    }
                }
            }
        }
    }
    else
    {
        result = 0;
    }
    if (noLock == 0)
        Unlock();
    return result;
}

// FUNCTION: 0x00A43720
CNetLayerBufferPool::~CNetLayerBufferPool() throw()
{
    for (int i = 0; i < kMaxPages; ++i)
        delete pages[i];
}
