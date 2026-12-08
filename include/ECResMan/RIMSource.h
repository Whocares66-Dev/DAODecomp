#pragma once
#include <stddef.h>
#include "ECResMan/ErfSource.h"
#include "Multithreading/Task.h"
namespace ECBase { class ECString; }
namespace ECResMan { class ReadRequest; }

namespace ECResMan
{
// sizeof 0x120 (push 0x120 before ctor 0x004CE270 in Create 0x004CE370);
// Multithreading::Task is the second base at +0xD0.
class RIMSource : public ErfSource, public Multithreading::Task
{
  public:
    virtual ~RIMSource(); // slot 0, 0x004CCEE0 (scalar deleting)
    virtual bool RequestRead(Resource *resource, unsigned int a, Multithreading::Task * b,
                             bool wait);             // slot 1, 0x004CC1B0
    virtual bool Add(ECBase::ECString *name, unsigned int size); // slot 4
    virtual bool Decrypt(unsigned char *bytes,
                         unsigned int size); // slot 6, 0x00821560 (folded Stub::ReturnTrue_8)
    virtual void Close();                    // slot 7, 0x004CCB00
    virtual int GetSortRank();               // slot 8
    virtual bool vf24();                     // new slot 9
    virtual bool vf28(int);                  // new slot 10
    virtual int Execute(float dt);           // Task slot 2, 0x004CE970

    RIMSource(ECBase::ECString *path, int prio, unsigned char flg);                                                   // 0x004CE270
    static void *__stdcall Create(ECBase::ECString *path, int priority, int unused, int unused2, unsigned char flag); // 0x004CE370
    unsigned int LoadDirectory();                                                                         // 0x004CC0A0
    bool AttachBlock();                                                                                   // 0x004CE8E0
    void EndRun();                                                                                        // 0x004CC800
    bool FinishLoad();                                                                                    // 0x004CCBE0
    int GetLoadPhase();                                                                                   // 0x004CC6D0
    bool Inflate();                                                                                       // 0x004CC370
    void LoadTextures();                                                                                  // 0x004CE760
    void Pump();                                                                                          // 0x004CC7A0
    bool ReadBlock();                                                                                     // 0x004CE5B0
    void SetLoadPhase(int phase);                                                                         // 0x004CC680
    void SetManagerState(int status);                                                                     // 0x004CC710
    bool StartLoad(bool noPendingUser, Multithreading::Task *continuationTask,
                   ReadRequest *continuationStatus); // 0x004CC5A0
    bool TryBeginRun(unsigned int *status);   // 0x004CC830

    static float s_infinity; // 0x00C2BF00, Pump 0x004CC7A0

    void *ptrE8;                 // +0xE8
    void *ptrEC;                 // +0xEC
    ECBase::ECString *wstrArr;   // +0xF0: delete[] in ~RIMSource 0x004CC9A0 and Execute
                                 // 0x004CE970; AttachBlock 0x004CE8E0 walks it as keys
    Multithreading::Task *objF4; // +0xF4
    ReadRequest *continuationStatus; // +0xF8: StartLoad 0x004CC5A0 stores its third
                                 // argument; FinishLoad 0x004CCBE0 queues it
    int loadPhase;               // +0xFC
    int blockOffset;             // +0x100: ReadBlock 0x004CE5B0 sets it (count*0x48+0x20 or
                                 // the first resource's offset)
    unsigned int packedSize;     // +0x104: ReadBlock 0x004CE5B0 (file size -
                                 // blockOffset); Inflate 0x004CC370 source length
    unsigned int unpackedSize;   // +0x108
    unsigned short word10C;      // +0x10C zeroed by the constructor 0x004CE325 (16-bit store)
    bool flag10E;                // +0x10E set to 1 by the constructor 0x004CE32C
    bool flag10F;                // +0x10F cleared by the constructor 0x004CE333
    bool flag110;                // +0x110 cleared by the constructor 0x004CE339; StartLoad
                                 // 0x004CC641 sets it to 1
    bool flag111;                // +0x111 set to 1 by the constructor 0x004CE33F; FinishLoad
                                 // 0x004CCC91/0x004CCD40 clear it
    char pad_0112[2];            // +0x112 unproven
    int word114;                 // +0x114 -1 from the constructor (0x004CE2DD); read by
                                 // FinishLoad 0x004CCC6D
    int word118;                 // +0x118 -1 from the constructor (0x004CE2E3); read by
                                 // FinishLoad 0x004CCC5A
    char pad_011C[4];            // +0x11C no instruction reads or writes it; the allocation
                                 // is 0x120 (unproven: possibly tail alignment)
};
} // namespace ECResMan
typedef char RIMSource_size[sizeof(ECResMan::RIMSource) == 0x120 ? 1 : -1];
typedef char RIMSource_task[offsetof(ECResMan::RIMSource, loadPhase) == 0xFC ? 1 : -1];
