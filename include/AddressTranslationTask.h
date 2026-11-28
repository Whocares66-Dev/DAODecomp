#pragma once

struct NetHolder
{
    int pad[0x32];
    void *sub;
};

#include "Multithreading/Task.h"

#include "ECBase/ECString.h"

class AddressTranslationTask : public Multithreading::Task
{
  public:
    virtual ~AddressTranslationTask()
    {
    }                                  // slot 0, 0x00A41640
    virtual int Execute(float unused); // override slot 2, matched, 0x00A41560
    AddressTranslationTask(NetHolder *owner,
                           const ECBase::PoolCharString &hostName); // 0x00A415C0
    NetHolder *holder18;                                            // +0x18 own, 2 files
    ECBase::PoolCharString hostName; // +0x1C (narrow host name, ECString::ToNarrow 0x004C3AE0) own,
                                     // 1 files; also: int unk1C (own, 1 files); overlapped by
                                     // weaker: int[5] unk20 +0x20, unsigned unk34 +0x34
};
