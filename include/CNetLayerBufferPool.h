#pragma once

#include "Multithreading/Mutex.h"
#include "CNetLayerBufferPage.h"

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
    unsigned short firstUsedId;      // +0x0
    unsigned short unk2;             // +0x2
    unsigned int currentPage;        // +0x4
    unsigned int usedCount;          // +0x8
    unsigned int peakUsedCount;      // +0xC
    unsigned int pageCount;          // +0x10
    unsigned int peakPageCount;      // +0x14
    CNetLayerBufferPage *pages[256]; // +0x18
    Multithreading::Mutex mutex;     // +0x418
};
