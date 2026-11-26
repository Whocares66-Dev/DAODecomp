#include "ReceiveUDPTask.h"
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Task.h"

// From src/Network/0x00A411F0_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A411F0
ReceiveUDPTask::ReceiveUDPTask(unsigned int socket, void* owner)
    : Multithreading::Task(4)
{
    unk18 = (Multithreading::Task*)new EC::ITimer();
    unk20 = socket;
    unk1C = owner;
}

// From src/Network/0x00A41280_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A41280
ReceiveUDPTask::~ReceiveUDPTask()
{
    delete unk18;
}
