#pragma once

class CNetLayerBufferPage
{
  public:
    CNetLayerBufferPage();
    ~CNetLayerBufferPage();
    unsigned char GetFirstFreeSlot();
    unsigned char FindFirstUsedSlot();
    unsigned int GetRefCount(unsigned char slot);
    unsigned int ChangeRefCount(unsigned char slot, int delta);
    void *GetBuffer(unsigned char slot);
    int GetSlot(unsigned char slot, void **buffer, unsigned int *length, unsigned int *tag, unsigned char *next);
    int SetData(unsigned char slot, const void *data, unsigned int size, unsigned int aux, int unused);
    unsigned char firstFreeSlot;  // +0x0
    unsigned char usedSlots;      // +0x1
    char pad_0002[0x2];           // +0x2 unproven
    unsigned int endpointIds[64]; // +0x4
    unsigned int refCounts[64];   // +0x104
    unsigned int sizes[64];       // +0x204
    void *buffers;                // +0x304
};
