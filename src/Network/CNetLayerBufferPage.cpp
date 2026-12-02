#include "CNetLayerBufferPage.h"

extern const unsigned int DAT_00B58DF4;

extern const unsigned int DAT_00B58E08;

extern const unsigned int DAT_00B58DFC;

extern const unsigned int DAT_00B58E08;

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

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

// From src/Network/0x00A42F60_CNetLayerBufferPage_GetFirstFreeSlot.cpp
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

// From src/Network/0x00A42F70_CNetLayerBufferPage_FindFirstUsedSlot.cpp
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

// From src/Network/0x00A42F90_CNetLayerBufferPage_GetRefCount.cpp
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
