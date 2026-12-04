#pragma once

#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "CNetLayerBufferPage.h"  // verified class header (tools/adopt.py)
#include "CNetLayerBufferPage.h"
#include "Multithreading/Mutex.h"

class CNetLayerBufferPool
{
  public:
    int Lock();
    int Unlock();
    unsigned short GetFirstUsedId(int noLock);
    unsigned short AllocateId(int noLock); // 0x00A431F0 (not decompiled yet)
    CNetLayerBufferPool();
    int SetData(unsigned short id, const void *data, unsigned int size, unsigned int aux, int locked, int unused);
    // 0x00A433E0: a 16-bit id (only its two bytes are read: bh is the page, the
    // dword is pushed on as GetSlot's byte)
    int GetData(unsigned short id, void **outData, unsigned int *outSize, unsigned int *outAux,
                unsigned short *outNextId, int locked);
    void *GetBuffer(unsigned short id, int noLock);
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
    ~CNetLayerBufferPool() throw();
    unsigned short firstUsedId;      // +0x0 own, 4 files [type?]; also: uint16_t
                                     // firstUsedId (structs.csv, 1 files)
    unsigned short unk2;             // +0x2 own, 4 files
    unsigned int currentPage;        // +0x4 own, 3 files; also: int unk4 (own, 1 files)
    unsigned int usedCount;          // +0x8 own, 3 files; also: int usedCount (own, 1 files)
    unsigned int peakUsedCount;      // +0xC own, 3 files
    unsigned int pageCount;          // +0x10 own, 3 files
    unsigned int peakPageCount;      // +0x14 own, 3 files
    CNetLayerBufferPage *pages[256]; // +0x18 own, 5 files
    Multithreading::Mutex mutex;     // +0x418 own, 6 files [width from tsv]; overlapped by weaker:
                                     // Multithreading::Mutex mutex +0x40C
};
