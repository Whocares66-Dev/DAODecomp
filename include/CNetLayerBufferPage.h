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
    unsigned char firstFreeSlot;  // +0x0 own, 7 files [type?]; also: uint8_t
                                  // firstFreeSlot (structs.csv, 1 files)
    unsigned char usedSlots;      // +0x1 own, 7 files; also: uint8_t usedSlots
                                  // (structs.csv, 1 files)
    char pad_0002[0x2];           // +0x2 unproven
    unsigned int endpointIds[64]; // +0x4 own, 8 files
    unsigned int refCounts[64];   // +0x104 own, 8 files
    unsigned int sizes[64];       // +0x204 own, 8 files
    void *buffers;                // +0x304 own, 9 files
};
