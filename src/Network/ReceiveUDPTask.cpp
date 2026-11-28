#include "ReceiveUDPTask.h"
#include "EC/ITimer.h"
#include "Multithreading/Task.h"
#include <winsock2.h>
#include "Multithreading/ThreadManager.h"
#include "EngineServices.h"
#include "RandomGenerator.h"
#include "CClientExoApp.h"
#include "CNetLayer.h"
#include "dao_x87.h"

extern int DAT_00C4BE88;

// From src/Network/0x00A411F0_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A411F0
ReceiveUDPTask::ReceiveUDPTask(unsigned int socket, void *owner) : Multithreading::Task(4)
{
    unk18 = (Multithreading::Task *)new EC::ITimer();
    unk20 = socket;
    unk1C = owner;
}

// From src/Network/0x00A41280_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A41280
ReceiveUDPTask::~ReceiveUDPTask()
{
    delete unk18;
}

// FUNCTION: 0x00A412E0
int ReceiveUDPTask::Execute(float timeBudget)
{
    if (Multithreading::ThreadManager::Get()->IsShuttingDown())
    {
        return 4;
    }

    EC::ITimer *timer = (EC::ITimer *)unk18;
    timer->Update(0.0f);

    CClientExoApp *owner = (CClientExoApp *)unk1C;
    CNetLayer *net = owner->netLayer;
    int result;
    if (net != 0)
    {
        timeval tv;
        fd_set readfds;
        int ready;

        tv.tv_sec = 0;
        tv.tv_usec = DAO_FloatToInt((float)(timeBudget * 1000000.0));

        do
        {
            readfds.fd_count = 1;
            readfds.fd_array[0] = unk20;
            ready = select(unk20 + 1, &readfds, 0, 0, &tv);
            if (ready > 0)
            {
                ((RandomGenerator *)EngineServices::GetRandomGenerator())->AddTimingEntropy();
                net->ReceiveDatagram(DAT_00C4BE88, unk20, 0, 1);
            }
            tv.tv_usec -= DAO_FloatToInt((float)(((EC::ITimer *)unk18)->SinceUpdate() * 1000000.0));
        } while (ready > 0 && tv.tv_usec > 0);

        if (ready != -1)
        {
            result = 2;
        }
        else
        {
            result = 4;
        }
    }
    else
    {
        result = 5;
    }

    if (result == 4 || result == 5)
    {
        delete this;
    }
    return result;
}
