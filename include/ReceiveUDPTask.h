#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 2 overrides.
#include "Multithreading/Task.h"
#include <stddef.h>
namespace Multithreading
{
class Task;
}

class ReceiveUDPTask : public Multithreading::Task
{
  public:
    virtual ~ReceiveUDPTask();                        // override slot 0, 0x00A41540
    virtual int Execute(float dt);                    // override slot 2, 0x00A412E0
    ReceiveUDPTask(unsigned int socket, void *owner); // 0x00A411F0

    Multithreading::Task *unk18; // +0x18
    void *unk1C;                 // +0x1C
    unsigned int unk20;          // +0x20
};
typedef char ReceiveUDPTask_off_unk18[offsetof(ReceiveUDPTask, unk18) == 0x18 ? 1 : -1];
typedef char ReceiveUDPTask_off_unk1C[offsetof(ReceiveUDPTask, unk1C) == 0x1C ? 1 : -1];
typedef char ReceiveUDPTask_off_unk20[offsetof(ReceiveUDPTask, unk20) == 0x20 ? 1 : -1];
typedef char ReceiveUDPTask_size[sizeof(ReceiveUDPTask) == 0x24 ? 1 : -1];
