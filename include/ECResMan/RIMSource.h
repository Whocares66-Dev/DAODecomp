#pragma once
#include <stddef.h>
#include "ECResMan/ErfSource.h"
#include "Multithreading/Task.h"

namespace ECResMan {
// sizeof 0x11C (proven-class-sizes); Multithreading::Task is the second base at +0xD0.
class RIMSource : public ErfSource, public Multithreading::Task {
public:
    virtual ~RIMSource();  // slot 0, 0x004CCEE0 (scalar deleting)
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool wait);  // slot 1, 0x004CC1B0
    virtual bool Add(void* name, unsigned int size);  // slot 4
    virtual void Close();  // slot 7, 0x004CCB00
    virtual int GetSortRank();  // slot 8
    virtual void vf24();  // new slot 9
    virtual void vf28();  // new slot 10
    virtual int Execute(float dt);  // Task slot 2, 0x004CE970

    RIMSource(void* path, int prio, unsigned char flg);  // 0x004CE270
    static void* __stdcall Create(void* path, int priority, int unused, int unused2, unsigned char flag);  // 0x004CE370
    bool AttachBlock();  // 0x004CE8E0
    void EndRun();  // 0x004CC800
    bool FinishLoad();  // 0x004CCBE0
    int GetLoadPhase();  // 0x004CC6D0
    bool Inflate();  // 0x004CC370
    void LoadTextures();  // 0x004CE760
    void Pump();  // 0x004CC7A0
    bool ReadBlock();  // 0x004CE5B0
    void SetLoadPhase(int phase);  // 0x004CC680
    void SetManagerState(int status);  // 0x004CC710
    bool StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus);  // 0x004CC5A0
    bool TryBeginRun(unsigned int* status);  // 0x004CC830

    void* ptrE8;  // +0xE8
    void* ptrEC;  // +0xEC
    void* wstrArr;  // +0xF0
    Multithreading::Task* objF4;  // +0xF4
    char padF8[4];
    int loadPhase;  // +0xFC
    char pad100[8];
    unsigned int unpackedSize;  // +0x108
    char pad10C[0x10];
};
}
typedef char RIMSource_size[sizeof(ECResMan::RIMSource) == 0x11C ? 1 : -1];
typedef char RIMSource_task[offsetof(ECResMan::RIMSource, loadPhase) == 0xFC ? 1 : -1];
