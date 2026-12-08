// The original translation unit of CNetLayerInternal + ReceiveUDPTask + AddressTranslationTask + CNetLayerPlayerInfo
// (0x00A40740..0x00A417B0).

#include "PCH/CorePCH.h"
#include "ReceiveUDPTask.h"
#include <winsock2.h>
#include "AddressTranslationTask.h"
#include "ECBase/ECString.h"
#include "Multithreading/ThreadManager.h"
#include "CNetLayerInternal.h"
#include <stddef.h>
#include "EC/ITimer.h"
#include "Multithreading/Task.h"
#include "EngineServices.h"
#include "RandomGenerator.h"
#include "CClientExoApp.h"
#include "CNetLayer.h"
#include "dao_x87.h"
#include "INetLayer.h"
#include "CNetLayerPlayerInfo.h"

extern const unsigned short DAT_00B58EA8;

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport

extern const int DAT_00B58DE0;

extern const int DAT_00B58E00;

extern const int DAT_00B58DE4;

extern const int DAT_00B58DE8;

extern const unsigned int DAT_00B58E08;

extern const unsigned int DAT_00B58DF4;

extern const int DAT_00B58E2C;

extern ECBase::ECString g_emptyString;

extern const unsigned char DAT_00B58DF0;

extern const unsigned char DAT_00B58DF1;

namespace Network
{
void FormatLastWinSockError();

} // namespace Network

extern int g_udpNetworkHandle;

struct hostent;

extern "C" __declspec(dllimport) hostent *__stdcall gethostbyname(const char *name);

// All seven members call the engine pool string constructor/destructor.

// From src/Network/0x00A40740_CNetLayerInternal_CNetLayerInternal.cpp
// FUNCTION: 0x00A40740
CNetLayerInternal::CNetLayerInternal(CClientExoApp *owner) : endpointMutex(true, 0), resolveMutex(true, 0)
{
    endpointCapacity = 8;
    this->owner = owner;

    endpointHighWater = 0;
    localAddressesFilled = 0;
    localAddressCount = 0;

    for (int i = 0; i < 8; ++i)
        sockets[i] = -1;

    endpointKinds = new unsigned char[*(&endpointCapacity)];
    endpointLastSeenTicks = new unsigned int[endpointCapacity];
    endpointPins = new unsigned int[endpointCapacity];
    endpointRecords = new sockaddr_in[endpointCapacity];
    unsigned int i = 0;
    if (i < endpointCapacity)
    {
        do
        {
            endpointKinds[i] = 0;
            endpointLastSeenTicks[i] = 0;
            endpointPins[i] = 0;
            sockaddr_in *r = endpointRecords + i;
            *r = sockaddr_in();
            ++i;
        } while (i < endpointCapacity);
    }
    endpointHighWater = 0;
    StartWinSock();
    bufferPool = new CNetLayerBufferPool();
    reading = 0;
    readCurrentId = DAT_00B58EA8;
    readNextId = DAT_00B58EA8;
    openUdpFlag = -1;
}

// From src/Network/0x00A408E0_CNetLayerInternal_IsSocketOpen.cpp
// FUNCTION: 0x00A408E0
int CNetLayerInternal::IsSocketOpen(int kind)
{
    if (kind != 1 || sockets[1] == -1)
        return 0;
    return 1;
}

// From src/Network/0x00A40900_CNetLayerInternal_GetBoundPort.cpp
// FUNCTION: 0x00A40900
unsigned int CNetLayerInternal::GetBoundPort(int kind)
{
    unsigned int result = 0xffffffff;
    if (kind == 1 && sockets[1] != (int)0xffffffff)
    {
        result = udpPort;
    }
    return result;
}

// From src/Network/0x00A40920_CNetLayerInternal_SendDatagram.cpp
// FUNCTION: 0x00A40920
int CNetLayerInternal::SendDatagram(int endpointId, void *data, unsigned int size, int kind, unsigned short port)
{
    sockaddr sa;
    if (endpointId == -1 && kind == 1)
    {
        sa.sa_family = 2;
        *(unsigned short *)&sa.sa_data[0] = htons(port);
        *(unsigned int *)&sa.sa_data[2] = htonl(0xffffffff);
        int r = sendto(sockets[3], (const char *)data, size, 0, &sa, 16);
        return r != -1;
    }
    if ((unsigned int)endpointId < endpointCapacity && endpointKinds[endpointId] == 1)
    {
        sa.sa_family = 2;
        *(unsigned short *)&sa.sa_data[0] = htons(endpointRecords[endpointId].sin_port);
        *(unsigned int *)&sa.sa_data[2] = endpointRecords[endpointId].sin_addr.s_addr;
        int r = sendto(sockets[3], (const char *)data, size, 0, &sa, 16);
        return r != -1;
    }
    return 0;
}

// From src/Network/0x00A40A30_CNetLayerInternal_BeginReadDatagrams.cpp
// FUNCTION: 0x00A40A30
int CNetLayerInternal::BeginReadDatagrams()
{
    reading = 1;
    bufferPool->Lock();
    readCurrentId = bufferPool->GetFirstUsedId(1);
    readNextId = DAT_00B58EA8;
    return 1;
}

// From src/Network/0x00A40A70_CNetLayerInternal_ReadNextDatagram.cpp
// FUNCTION: 0x00A40A70
int CNetLayerInternal::ReadNextDatagram(unsigned int *outSender, void **outData, unsigned int *outSize)
{
    int result = bufferPool->GetData(readCurrentId, outData, outSize,
                                     outSender, &readNextId, reading);
    if (result == 1)
    {
        bufferPool->Unlock();
    }
    return result;
}

// From src/Network/0x00A40AC0_CNetLayerInternal_AdvanceDatagramRead.cpp
// FUNCTION: 0x00A40AC0
int CNetLayerInternal::AdvanceDatagramRead()
{
    bufferPool->Lock();
    bufferPool->ChangeRefCount(readCurrentId, -1, reading);
    readCurrentId = readNextId;
    return 1;
}

// From src/Network/0x00A40B00_CNetLayerInternal_EndReadDatagrams.cpp
// FUNCTION: 0x00A40B00
int CNetLayerInternal::EndReadDatagrams()
{
    reading = 0;
    readCurrentId = DAT_00B58EA8;
    readNextId = DAT_00B58EA8;
    bufferPool->Unlock();
    return 1;
}

// From src/Network/0x00A40B40_CNetLayerInternal_ParseAddressString.cpp
// FUNCTION: 0x00A40B40
int CNetLayerInternal::ParseAddressString(char *text, int *outKind, unsigned int *outAddress, void *unused,
                                          unsigned int *outPort)
{
    unsigned long a, b, c, d;
    char buf[32];
    char *cp;
    int n = sscanf(text, "%lu.%lu.%lu.%lu:%lu", &a, &b, &c, &d, (unsigned long *)outPort);
    char *s = text;
    char *dst = buf - (int)text;
    char ch;
    do
    {
        ch = *s;
        dst[(int)s] = ch;
        s = s + 1;
    } while (ch != '\0');
    cp = strtok(buf, ":");
    if (n == 5)
    {
        *outKind = 1;
        *outAddress = inet_addr(cp);
        return 1;
    }
    return 0;
}

// From src/Network/0x00A40C00_CNetLayerInternal_FindOrAddEndpoint.cpp
// FUNCTION: 0x00A40C00
int CNetLayerInternal::FindOrAddEndpoint(int kind, void *address, int unused, unsigned int port)
{
    const unsigned int noEndpoint = static_cast<unsigned int>(-3);
    unsigned int index;
    unsigned int slot = noEndpoint;
    Multithreading::Mutex *mutex = &endpointMutex;

    mutex->Lock(-1);
    index = 0;
    do
    {
        if (slot == noEndpoint && endpointKinds[index] == 0)
            slot = index;

        if (endpointKinds[index] == 1 && kind == 1)
        {
            int comparison = memcmp(address, &endpointRecords[index].sin_addr, sizeof(endpointRecords->sin_addr));
            if (comparison >= 0 && comparison == 0 && port == endpointRecords[index].sin_port)
            {
                mutex->Unlock();
                return index;
            }
        }
        ++index;
    } while (index <= endpointHighWater);

    if (slot == noEndpoint)
    {
        unsigned int capacity = endpointCapacity + 4;
        unsigned char *kinds = new unsigned char[capacity];
        unsigned int *ticks = new unsigned int[capacity];
        unsigned int *pins = new unsigned int[capacity];
        sockaddr_in *records = new sockaddr_in[capacity];

        memcpy(kinds, endpointKinds, endpointCapacity);
        memcpy(ticks, endpointLastSeenTicks, endpointCapacity * sizeof(*ticks));
        memcpy(pins, endpointPins, endpointCapacity * sizeof(*pins));
        memcpy(records, endpointRecords, endpointCapacity * sizeof(*records));

        slot = endpointCapacity;
        if (slot < capacity)
        {
            sockaddr_in *record = records + slot;
            do
            {
                kinds[slot] = 0;
                ticks[slot] = 0;
                pins[slot] = 0;
                *record = sockaddr_in();
                ++slot;
                ++record;
            } while (slot < capacity);
        }

        delete[] endpointKinds;
        endpointKinds = kinds;
        delete[] endpointLastSeenTicks;
        endpointLastSeenTicks = ticks;
        delete[] endpointPins;
        endpointPins = pins;
        delete[] endpointRecords;
        slot = endpointCapacity;
        endpointRecords = records;
        endpointCapacity = capacity;
    }

    if (slot != noEndpoint)
    {
        if (kind == 1)
        {
            endpointKinds[slot] = 1;
            memcpy(&endpointRecords[slot].sin_addr, address, sizeof(endpointRecords->sin_addr));
            endpointRecords[slot].sin_port = static_cast<unsigned short>(port);
        }
        for (unsigned int i = slot; i < endpointCapacity; ++i)
        {
            if (endpointHighWater < i)
                endpointHighWater = i;
            if (endpointKinds[i] == 0)
                break;
        }
        mutex->Unlock();
        return slot;
    }

    mutex->Unlock();
    return -3;
}

// From src/Network/0x00A40F10_CNetLayerInternal_GetEndpointPort.cpp
// FUNCTION: 0x00A40F10
int CNetLayerInternal::GetEndpointPort(unsigned int endpointId)
{
    if (endpointId < endpointCapacity)
    {
        return endpointRecords[endpointId].sin_port;
    }
    return -1;
}

// From src/Network/0x00A40F30_CNetLayerInternal_GetEndpointAddress.cpp
// FUNCTION: 0x00A40F30
int CNetLayerInternal::GetEndpointAddress(unsigned int endpointId, int *outKind, unsigned int **outAddress, int unused,
                                          unsigned int *outPort)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0 && endpointKinds[endpointId] == 1)
    {
        *outKind = 1;
        **outAddress = endpointRecords[endpointId].sin_addr.s_addr;
        *outPort = endpointRecords[endpointId].sin_port;
        return 1;
    }
    return 0;
}

// From src/Network/0x00A40F90_CNetLayerInternal_IsLocalAddress.cpp
// FUNCTION: 0x00A40F90
int CNetLayerInternal::IsLocalAddress(int kind, void *address, int unused)
{
    __assume(address != 0);
    if (kind == 1)
    {
        if (!localAddressesFilled)
        {
            FillLocalAddressList(1);
            if (!localAddressesFilled)
                return 0;
        }
        for (int i = 0; i < localAddressCount; ++i)
        {
            if (memcmp(address, &localAddresses[i * 4], 4) == 0)
                return 1;
        }
    }
    return 0;
}

// From src/Network/0x00A41080_CNetLayerInternal_GetLocalAddressCount.cpp
// FUNCTION: 0x00A41080
int CNetLayerInternal::GetLocalAddressCount(int kind)
{
    if (kind == 1)
    {
        if (localAddressesFilled == 0)
        {
            FillLocalAddressList(1);
            if (localAddressesFilled == 0)
                return 0;
        }
        return localAddressCount;
    }
    return 0;
}

// From src/Network/0x00A410B0_CNetLayerInternal_TouchEndpoint.cpp
// FUNCTION: 0x00A410B0
int CNetLayerInternal::TouchEndpoint(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0)
    {
        endpointLastSeenTicks[endpointId] = GetTickCount();
        return 1;
    }
    return 0;
}

// From src/Network/0x00A410F0_CNetLayerInternal_ClearEndpointPins.cpp
// FUNCTION: 0x00A410F0
void CNetLayerInternal::ClearEndpointPins()
{
    for (unsigned int i = 0; i < endpointCapacity; ++i)
        endpointPins[i] = 0;
}

// From src/Network/0x00A41120_CNetLayerInternal_SetEndpointPin.cpp
// FUNCTION: 0x00A41120
int CNetLayerInternal::SetEndpointPin(unsigned int endpointId, int pinned)
{
    if (endpointId < endpointCapacity)
    {
        if (endpointKinds[endpointId] != 0 && pinned == 1)
        {
            endpointPins[endpointId] = 1;
            return 1;
        }
        if (pinned == 0)
        {
            endpointPins[endpointId] = 0;
            return 1;
        }
    }
    return 0;
}

// From src/Network/0x00A41170_CNetLayerInternal_PurgeIdleEndpoints.cpp
// FUNCTION: 0x00A41170
void CNetLayerInternal::PurgeIdleEndpoints(unsigned int idleSeconds)
{
    unsigned int limit = idleSeconds * 1000;
    unsigned int i = 0;
    if (endpointCapacity > 0)
    {
        do
        {
            if (endpointKinds[i] != 0 && endpointPins[i] == 0 && GetTickCount() - endpointLastSeenTicks[i] >= limit)
            {
                endpointKinds[i] = 0;
                endpointLastSeenTicks[i] = 0;
                memset(endpointRecords + i, 0, sizeof(sockaddr_in));
            }
            ++i;
        } while (i < endpointCapacity);
    }
}

// From src/Network/0x00A411F0_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A411F0
ReceiveUDPTask::ReceiveUDPTask(unsigned int udpSocket, CClientExoApp *owner) : Multithreading::Task(4)
{
    receiveTimer = new EC::ITimer();
    this->udpSocket = udpSocket;
    this->owner = owner;
}

// From src/Network/0x00A41280_ReceiveUDPTask_ReceiveUDPTask.cpp
// FUNCTION: 0x00A41280
ReceiveUDPTask::~ReceiveUDPTask()
{
    delete receiveTimer;
}

// FUNCTION: 0x00A412E0
int ReceiveUDPTask::Execute(float timeBudget)
{
    if (Multithreading::ThreadManager::Get()->IsShuttingDown())
    {
        return 4;
    }

    EC::ITimer *timer = receiveTimer;
    timer->Update(0.0f);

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
            readfds.fd_array[0] = udpSocket;
            ready = select(udpSocket + 1, &readfds, 0, 0, &tv);
            if (ready > 0)
            {
                EngineServices::GetRandomGenerator()->AddTimingEntropy();
                net->ReceiveDatagram(g_udpNetworkHandle, udpSocket, 0, 1);
            }
            tv.tv_usec -= DAO_FloatToInt((float)(receiveTimer->SinceUpdate() * 1000000.0));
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

// From src/Network/0x00A41410_CNetLayerInternal_ReleaseTables.cpp
// FUNCTION: 0x00A41410
void CNetLayerInternal::ReleaseTables()
{
    if (bufferPool != 0)
    {
        delete bufferPool;
    }
    if (endpointKinds != 0)
    {
        operator delete(endpointKinds);
    }
    if (endpointLastSeenTicks != 0)
    {
        operator delete(endpointLastSeenTicks);
    }
    if (endpointPins != 0)
    {
        operator delete(endpointPins);
    }
    if (endpointRecords != 0)
    {
        operator delete(endpointRecords);
    }
    endpointHighWater = 0;
}

// From src/Network/0x00A41480_CNetLayerInternal_QueueReceivedDatagram.cpp
// FUNCTION: 0x00A41480
void CNetLayerInternal::QueueReceivedDatagram(void *data, int size, unsigned int endpointId)
{
    bufferPool->Lock();
    TouchEndpoint(endpointId);
    unsigned short id = bufferPool->AllocateId(1);
    if (id != DAT_00B58EA8)
    {
        int r = bufferPool->SetData(id, data, size, endpointId, false, 1);
        if (r == 1)
        {
            bufferPool->ChangeRefCount(id, 1, 1);
        }
    }
    bufferPool->Unlock();
}

// From src/Network/0x00A41500_CNetLayerInternal_IsEndpointAddressLocal.cpp
// FUNCTION: 0x00A41500
int CNetLayerInternal::IsEndpointAddressLocal(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0 && endpointKinds[endpointId] == 1)
    {
        return IsLocalAddress(1, &endpointRecords[endpointId].sin_addr, 0);
    }
    return 0;
}

// From src/Network/0x00A41560_AddressTranslationTask_Execute.cpp
// FUNCTION: 0x00A41560
int AddressTranslationTask::Execute(float unused)
{
    INetLayer *obj = holder18->netLayer;
    hostent *phVar2 = gethostbyname(hostName.c_str());
    int result;
    if (obj != 0)
    {
        obj->SetResolvedHost(phVar2);
        result = 3;
    }
    else
    {
        result = 5;
    }
    delete this;
    return result;
}

// From src/Network/0x00A415C0_AddressTranslationTask_AddressTranslationTask.cpp
// FUNCTION: 0x00A415C0
AddressTranslationTask::AddressTranslationTask(CClientExoApp *owner, const ECBase::PoolCharString &name)
    : Multithreading::Task(4)
{
    holder18 = owner;
    hostName.assign(name, 0, 0xffffffff);
}

// CNetLayerInternal socket, endpoint, and framing constants (GOG .rdata 0x00B58DE0..0x00B58E37, 88 B).
// Defined after the methods above so VC8 keeps loading them from .rdata rather than folding them.
extern const int DAT_00B58DE0 = 8;

extern const int DAT_00B58DE4 = 1;

extern const int DAT_00B58DE8 = 3;

extern const int DAT_00B58DEC = 4;

extern const unsigned char DAT_00B58DF0 = 0;

extern const unsigned char DAT_00B58DF1 = 1;

extern const unsigned int DAT_00B58DF4 = 0xFFFFFFFDU;

extern const int DAT_00B58DF8 = -1;

extern const unsigned int DAT_00B58DFC = 0x400U;

extern const int DAT_00B58E00 = 1;

extern const int DAT_00B58E04 = 8;

extern const unsigned int DAT_00B58E08 = 0x3C0U;

extern const unsigned int DAT_00B58E0C = 512;

extern const unsigned int DAT_00B58E10 = 0xCU;

extern const unsigned int DAT_00B58E14 = 3U;

extern const unsigned int DAT_00B58E18 = 0U;

extern const unsigned int DAT_00B58E1C = 1U;

extern const unsigned int DAT_00B58E20 = 2U;

extern const unsigned int DAT_00B58E24 = 900U;

extern const int DAT_00B58E28 = -1;

extern const int DAT_00B58E2C = 2;

extern const int DAT_00B58E30 = 0;

extern const int DAT_00B58E34 = 1;
