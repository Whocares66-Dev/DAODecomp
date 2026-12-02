#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 2 overrides.
#include "Multithreading/Task.h"
#include <stddef.h>
class CClientExoApp;
namespace EC
{
class ITimer;
}

class ReceiveUDPTask : public Multithreading::Task
{
  public:
    virtual ~ReceiveUDPTask();                                    // override slot 0, 0x00A41540
    virtual int Execute(float dt);                                // override slot 2, 0x00A412E0
    ReceiveUDPTask(unsigned int udpSocket, CClientExoApp *owner); // 0x00A411F0

    EC::ITimer *receiveTimer; // +0x18
    CClientExoApp *owner;     // +0x1C
    unsigned int udpSocket;   // +0x20
};
typedef char ReceiveUDPTask_off_receiveTimer[offsetof(ReceiveUDPTask, receiveTimer) == 0x18 ? 1 : -1];
typedef char ReceiveUDPTask_off_owner[offsetof(ReceiveUDPTask, owner) == 0x1C ? 1 : -1];
typedef char ReceiveUDPTask_off_udpSocket[offsetof(ReceiveUDPTask, udpSocket) == 0x20 ? 1 : -1];
typedef char ReceiveUDPTask_size[sizeof(ReceiveUDPTask) == 0x24 ? 1 : -1];
