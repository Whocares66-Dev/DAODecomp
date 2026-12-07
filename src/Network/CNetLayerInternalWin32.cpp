// The original translation unit of CNetLayerInternal Win32/WinSock methods + WinSockError (0x00A43760..0x00A454D0).

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"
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
#include "CNetLayer.h"
#include "dao_x87.h"
#include "INetLayer.h"
#include "CNetLayerPlayerInfo.h"

struct EndpointRecord
{
    int a, b, c, d;
};

extern const unsigned short DAT_00B58EA8;

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport

extern const int DAT_00B58DE0;

extern const int DAT_00B58E00;

extern const int DAT_00B58DE4;

extern const int DAT_00B58DE8;

extern const unsigned int DAT_00B58E08;

extern const unsigned int DAT_00B58DF4;

extern const int DAT_00B58E2C;

extern "C" void _ReadWriteBarrier();

struct SockAddrIn
{
    unsigned short family;
    unsigned short port;
    unsigned int addr;
    char zero[8];
};

extern ECBase::ECString g_emptyString;

extern const unsigned char DAT_00B58DF0;

extern const unsigned char DAT_00B58DF1;

namespace Network
{
void FormatLastWinSockError();

}

namespace
{
typedef CNetLayerInternal StdLayoutClass0;

typedef char StdOffset0_unk0[offsetof(StdLayoutClass0, winsockStarted) == 0x0 ? 1 : -1];

typedef char StdOffset0_sockets[offsetof(StdLayoutClass0, sockets) == 0x4 ? 1 : -1];

typedef char StdOffset0_udpPort[offsetof(StdLayoutClass0, udpPort) == 0x24 ? 1 : -1];

typedef char StdOffset0_udpSecondPort[offsetof(StdLayoutClass0, udpSecondPort) == 0x28 ? 1 : -1];

typedef char StdOffset0_endpointHighWater[offsetof(StdLayoutClass0, endpointHighWater) == 0x2C ? 1 : -1];

typedef char StdOffset0_endpointCapacity[offsetof(StdLayoutClass0, endpointCapacity) == 0x30 ? 1 : -1];

typedef char StdOffset0_endpointKinds[offsetof(StdLayoutClass0, endpointKinds) == 0x34 ? 1 : -1];

typedef char StdOffset0_endpointLastSeenTicks[offsetof(StdLayoutClass0, endpointLastSeenTicks) == 0x38 ? 1 : -1];

typedef char StdOffset0_endpointRecords[offsetof(StdLayoutClass0, endpointRecords) == 0x3C ? 1 : -1];

typedef char StdOffset0_endpointPins[offsetof(StdLayoutClass0, endpointPins) == 0x40 ? 1 : -1];

typedef char StdOffset0_localAddressesFilled[offsetof(StdLayoutClass0, localAddressesFilled) == 0x44 ? 1 : -1];

typedef char StdOffset0_localAddressCount[offsetof(StdLayoutClass0, localAddressCount) == 0x48 ? 1 : -1];

typedef char StdOffset0_pad_004C[offsetof(StdLayoutClass0, pad_004C) == 0x4C ? 1 : -1];

typedef char StdOffset0_localAddresses[offsetof(StdLayoutClass0, localAddresses) == 0x50 ? 1 : -1];

typedef char StdOffset0_endpointMutex[offsetof(StdLayoutClass0, endpointMutex) == 0x84C ? 1 : -1];

typedef char StdOffset0_bufferPool[offsetof(StdLayoutClass0, bufferPool) == 0x86C ? 1 : -1];

typedef char StdOffset0_reading[offsetof(StdLayoutClass0, reading) == 0x870 ? 1 : -1];

typedef char StdOffset0_readCurrentId[offsetof(StdLayoutClass0, readCurrentId) == 0x874 ? 1 : -1];

typedef char StdOffset0_readNextId[offsetof(StdLayoutClass0, readNextId) == 0x876 ? 1 : -1];

typedef char StdOffset0_resolveMutex[offsetof(StdLayoutClass0, resolveMutex) == 0x878 ? 1 : -1];

typedef char StdOffset0_resolveRequest[offsetof(StdLayoutClass0, resolveRequest) == 0x898 ? 1 : -1];

typedef char StdOffset0_pad_089C[offsetof(StdLayoutClass0, pad_089C) == 0x89C ? 1 : -1];

typedef char StdOffset0_resolving[offsetof(StdLayoutClass0, resolving) == 0xC9C ? 1 : -1];

typedef char StdOffset0_resolveFinished[offsetof(StdLayoutClass0, resolveFinished) == 0xCA0 ? 1 : -1];

typedef char StdOffset0_resolveSucceeded[offsetof(StdLayoutClass0, resolveSucceeded) == 0xCA4 ? 1 : -1];

typedef char StdOffset0_resolvedRecord[offsetof(StdLayoutClass0, resolvedRecord) == 0xCA8 ? 1 : -1];

typedef char StdOffset0_pad_0CB8[offsetof(StdLayoutClass0, pad_0CB8) == 0xCB8 ? 1 : -1];

typedef char StdOffset0_listingHostIpv4Address[offsetof(StdLayoutClass0, listingHostIpv4Address) == 0xCBC ? 1 : -1];

typedef char StdOffset0_pad_0CC0[offsetof(StdLayoutClass0, pad_0CC0) == 0xCC0 ? 1 : -1];

typedef char StdOffset0_listingHostPort[offsetof(StdLayoutClass0, listingHostPort) == 0xCC8 ? 1 : -1];

typedef char StdOffset0_pad_0CCA[offsetof(StdLayoutClass0, pad_0CCA) == 0xCCA ? 1 : -1];

typedef char StdOffset0_owner[offsetof(StdLayoutClass0, owner) == 0xCCC ? 1 : -1];

typedef char StdOffset0_tcpSockets[offsetof(StdLayoutClass0, tcpSockets) == 0xCD0 ? 1 : -1];

typedef char StdOffset0_tcpStates[offsetof(StdLayoutClass0, tcpStates) == 0xCF0 ? 1 : -1];

typedef char StdOffset0_openUdpFlag[offsetof(StdLayoutClass0, openUdpFlag) == 0xD10 ? 1 : -1];

} // namespace

extern int g_udpNetworkHandle;

struct hostent;

extern "C" __declspec(dllimport) hostent *__stdcall gethostbyname(const char *name);

// All seven members call the engine pool string constructor/destructor.

// FUNCTION: 0x00A43760
CNetLayerInternal::~CNetLayerInternal()
{
    unsigned int i = 0;
    if ((unsigned int)DAT_00B58DE0 > 0)
    {
        int(__stdcall * closeFn)(SOCKET) = closesocket;
        do
        {
            if (sockets[i] != 0xffffffff)
            {
                closeFn(sockets[i]);
                sockets[i] = 0xffffffff;
            }
            ++i;
        } while (i < (unsigned int)DAT_00B58DE0);
    }
    ReleaseTables();
    if (winsockStarted != 0)
    {
        WSACleanup();
    }
}

// From src/Network/0x00A43810_CNetLayerInternal_CloseUdpSockets.cpp
// FUNCTION: 0x00A43810
int CNetLayerInternal::CloseUdpSockets(int kind)
{
    if (kind == DAT_00B58E00)
    {
        if (sockets[DAT_00B58DE4] != -1)
        {
            closesocket(sockets[DAT_00B58DE4]);
            sockets[DAT_00B58DE4] = -1;
        }
        if (sockets[DAT_00B58DE8] != -1)
        {
            closesocket(sockets[DAT_00B58DE8]);
            sockets[DAT_00B58DE8] = -1;
        }
        return 1;
    }
    return 0;
}

// From src/Network/0x00A43880_CNetLayerInternal_StartWinSock.cpp
// FUNCTION: 0x00A43880
void CNetLayerInternal::StartWinSock()
{
    WSADATA wsaData;
    if (WSAStartup(2, &wsaData) == 0)
    {
        if ((char)wsaData.wVersion == 2 && (char)(wsaData.wVersion >> 8) == 0)
        {
            winsockStarted = 1;
            return;
        }
        WSACleanup();
    }
    winsockStarted = 0;
}

// From src/Network/0x00A43900_CNetLayerInternal_ReceiveDatagram.cpp
// FUNCTION: 0x00A43900
int CNetLayerInternal::ReceiveDatagram(int kind, int socket, int unused, int consume)
{
    unsigned int port;
    int size;
    unsigned int endpointId;
    int local_3d8;
    sockaddr local_3d4;
    char local_3c4[960];

    local_3d4.sa_family = 0;
    *(unsigned short *)local_3d4.sa_data = 0;
    if (kind != DAT_00B58E00)
        return 0;
    local_3d8 = 0x10;
    size =
        recvfrom(socket, local_3c4, DAT_00B58E08, ((consume != 0 ? -1 : 0) & 0xfffffffe) + 2, &local_3d4, &local_3d8);
    if (size == -1 || kind != DAT_00B58E00)
        return 0;
    port = ntohs(*(unsigned short *)(local_3d4.sa_data));
    endpointId = FindOrAddEndpoint(kind, local_3d4.sa_data + 2, 0, port);
    if (endpointId != DAT_00B58DF4)
    {
        QueueReceivedDatagram(local_3c4, size, endpointId);
    }
    return 0;
}

// From src/Network/0x00A439E0_CNetLayerInternal_FillLocalAddressList.cpp
// FUNCTION: 0x00A439E0
int CNetLayerInternal::FillLocalAddressList(int kind)
{
    char name[256];
    if (kind == DAT_00B58E00)
    {
        localAddressCount = 0;
        unsigned int addr = htonl(0x7f000001);
        localAddressCount = localAddressCount + 1;
        localAddresses[0] = addr;
        int i = 1;
        gethostname(name, 0xff);
        hostent *h = gethostbyname(name);
        if (h->h_addr_list[i] != 0)
        {
            unsigned int *out = &localAddresses[4];
            while (h->h_addr_list[i] != 0)
            {
                *out = *(unsigned int *)h->h_addr_list[i];
                localAddressCount = localAddressCount + 1;
                i = i + 1;
                out = out + 4;
            }
        }
        localAddressesFilled = 1;
        return 1;
    }
    return 1;
}

// From src/Network/0x00A43AB0_CNetLayerInternal_PollResolveHost.cpp
// FUNCTION: 0x00A43AB0
int CNetLayerInternal::PollResolveHost()
{
    resolveMutex.Lock(-1);
    int result;
    if (resolving == 0)
        result = 0;
    else if (resolveFinished == 0)
        result = DAT_00B58E2C;
    else
        result = resolveSucceeded;
    resolveMutex.Unlock();
    return result;
}

// From src/Network/0x00A43B10_CNetLayerInternal_GetResolvedAddress.cpp
// FUNCTION: 0x00A43B10
void CNetLayerInternal::GetResolvedAddress(unsigned int *outAddress)
{
    resolveMutex.Lock(-1);
    if (resolveFinished == 1 && resolveSucceeded == 1)
    {
        *outAddress = resolvedAddress;
    }
    resolveMutex.Unlock();
}

// From src/Network/0x00A43B50_CNetLayerInternal_EndResolveHost.cpp
// FUNCTION: 0x00A43B50
void CNetLayerInternal::EndResolveHost()
{
    resolveMutex.Lock(-1);
    if (resolveFinished == 0)
    {
        WSACancelAsyncRequest((HANDLE)resolveRequest);
    }
    resolving = 0;
    resolveFinished = 0;
    resolveSucceeded = 0;
    resolveMutex.Unlock();
}

// From src/Network/0x00A43BA0_CNetLayerInternal_ReceiveTcpSocket.cpp
// FUNCTION: 0x00A43BA0
int CNetLayerInternal::ReceiveTcpSocket(int *socketIndex, char **buffer, int *size)
{
    fd_set sockets;
    sockets.fd_count = 0;
    if (tcpStates[*socketIndex] == 1)
    {
        sockets.fd_array[0] = tcpSockets[*socketIndex];
        sockets.fd_count = 1;
    }
    if (select(*socketIndex + 1, &sockets, 0, 0, 0) == -1)
        return -1;
    if (__WSAFDIsSet(tcpSockets[*socketIndex], &sockets) == 1)
    {
        int result = recv(tcpSockets[*socketIndex], *buffer, *size, 0);
        if (result == 0)
        {
            _ReadWriteBarrier();
            return -1;
        }
        if (result == -1)
        {
            _ReadWriteBarrier();
            return -1;
        }
        if (result > 0)
        {
            *size = result;
            return 1;
        }
    }
    return 0;
}

// From src/Network/0x00A43C80_CNetLayerInternal_SendTcpSocket.cpp
// FUNCTION: 0x00A43C80
int CNetLayerInternal::SendTcpSocket(unsigned int index, void *data, int size)
{
    if (tcpStates[index] != 0 && index <= 7)
    {
        return send(tcpSockets[index], (const char *)data, size, 0) == size;
    }
    return 0;
}

// From src/Network/0x00A43CC0_CNetLayerInternal_CloseTcpSocket.cpp
// FUNCTION: 0x00A43CC0
int CNetLayerInternal::CloseTcpSocket(unsigned int index)
{
    if (tcpStates[index] == 0 || index > 7)
    {
        return 0;
    }
    closesocket(tcpSockets[index]);
    tcpStates[index] = 0;
    return 1;
}

// From src/Network/0x00A43D10_CNetLayerInternal_OpenUdpSockets.cpp
// FUNCTION: 0x00A43D10
int CNetLayerInternal::OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag)
{
    Multithreading::Task *waiter;
    SockAddrIn local30;
    SockAddrIn local20;
    int pad[2];

    openUdpFlag = flag;
    if (kind == DAT_00B58E00 && sockets[DAT_00B58DE4] == 0xffffffff && sockets[DAT_00B58DE8] == 0xffffffff)
    {
        sockets[DAT_00B58DE4] = socket(2, 2, 0);
        sockets[DAT_00B58DE8] = sockets[DAT_00B58DE4];
        if (sockets[DAT_00B58DE4] != 0xffffffff && sockets[DAT_00B58DE8] != 0xffffffff)
        {
            memset(&local30, 0, sizeof(local30));
            local30.family = 2;
            local30.addr = htonl(0);
            local30.port = htons((unsigned short)port);
            if (bind(sockets[DAT_00B58DE4], (sockaddr *)&local30, 0x10) != -1)
            {
                waiter = new ReceiveUDPTask(sockets[DAT_00B58DE4], static_cast<CClientExoApp *>(owner));
                if (Multithreading::ThreadManager::Get()->QueueTask(waiter, 0))
                {
                    struct
                    {
                        int len;
                        int optval;
                    } storage;
                    if (port == 0)
                    {
                        storage.len = 0x10;
                        if (getsockname(sockets[DAT_00B58DE4], (sockaddr *)&local30, &storage.len) == -1)
                            return CloseUdpSockets(kind), 0;
                        port = ntohs(local30.port);
                    }
                    {
                        storage.optval = 1;
                        if (setsockopt(sockets[DAT_00B58DE8], 0xffff, 0x20, (const char *)&storage.optval, 4) == -1)
                            return CloseUdpSockets(kind), 0;
                    }
                    {
                        if (secondPort == 0)
                        {
                            storage.len = 0x10;
                            if (getsockname(sockets[DAT_00B58DE8], (sockaddr *)&local20, &storage.len) == -1)
                                return CloseUdpSockets(kind), 0;
                            secondPort = ntohs(local20.port);
                        }
                        udpSecondPort = secondPort;
                        udpPort = port;
                        return 1;
                    }
                }
            }
        }
    fail:
        CloseUdpSockets(kind);
    }
    return 0;
}

// From src/Network/0x00A43F60_CNetLayerInternal_GetEndpointAddressString.cpp
// FUNCTION: 0x00A43F60
void *CNetLayerInternal::GetEndpointAddressString(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != DAT_00B58DF0 &&
        endpointKinds[endpointId] == DAT_00B58DF1)
    {
        static ECBase::ECString s_text(inet_ntoa(endpointRecords[endpointId].sin_addr));
        return &s_text;
    }
    return &g_emptyString;
}

// From src/Network/0x00A44020_CNetLayerInternal_GetLocalHostAddressString.cpp
// FUNCTION: 0x00A44020
void *CNetLayerInternal::GetLocalHostAddressString()
{
    static ECBase::ECString s_text;
    s_text.Assign(L"");
    int started = 0;
    char buf[256];
    struct
    {
        char pad[0x190];
    } wsa;
    if (gethostname(buf, 0xff) != 0)
    {
        if (WSAStartup(2, (WSADATA *)&wsa) != 0)
            return &s_text;
        started = 1;
        if (gethostname(buf, 0xff) != 0)
            return &s_text;
    }
    {
        hostent *h = gethostbyname(buf);
        if (h != 0)
        {
            char *text = inet_ntoa(*(struct in_addr *)h->h_addr_list[0]);
            ECBase::ECString tmp(text);
            s_text = tmp;
        }
    }
done:
    if (started)
        WSACleanup();
    return &s_text;
}

// From src/Network/0x00A44180_CNetLayerInternal_GetLocalAddressString.cpp
// FUNCTION: 0x00A44180
void *CNetLayerInternal::GetLocalAddressString(int kind, unsigned int index)
{
    if (kind == DAT_00B58E00 && localAddressesFilled != 0 && index < (unsigned int)localAddressCount)
    {
        unsigned char b0 = ((unsigned char *)&localAddresses[index * 4])[0];
        unsigned char b1 = ((unsigned char *)&localAddresses[index * 4])[1];
        unsigned char b2 = ((unsigned char *)&localAddresses[index * 4])[2];
        unsigned char b3 = ((unsigned char *)&localAddresses[index * 4])[3];
        static ECBase::ECString s_text;
        ECBase::ECString::Format(&s_text, L"%d.%d.%d.%d", b0, b1, b2, b3);
    }
    return &g_emptyString;
}

// From src/Network/0x00A44270_CNetLayerInternal_BeginResolveHost.cpp
// FUNCTION: 0x00A44270
void CNetLayerInternal::BeginResolveHost(const ECBase::ECString &host)
{
    resolveMutex.Lock(-1);
    resolvedRecord = sockaddr_in();
    resolving = 1;
    resolveFinished = 0;
    resolveSucceeded = 0;
    ECBase::PoolCharString tmp = host.ToNarrow();
    if (*tmp.c_str() < 'A')
        goto lower;
    if (*tmp.c_str() <= 'Z')
        goto task;
lower:
    if (*tmp.c_str() < 'a' || *tmp.c_str() > 'z')
        goto inet;
task: {
    Multithreading::Task *waiter = (Multithreading::Task *)new AddressTranslationTask((NetHolder *)owner, tmp);
    bool ok = Multithreading::ThreadManager::Get()->QueueTask(waiter, 0);
    if (!ok)
        resolving = 0;
}
    goto done;
inet: {
    unsigned int addr = inet_addr(tmp.c_str());
    resolveSucceeded = 1;
    resolveFinished = 1;
    resolvedRecord = sockaddr_in();
    resolvedRecord.sin_addr.s_addr = addr;
}
done:
    resolveMutex.Unlock();
}

namespace Network
{
// FUNCTION: 0x00A44410
void __cdecl FormatLastWinSockError()
{
    ECBase::ECString text("No Error");
    int error = WSAGetLastError();
    switch (error)
    {
    case WSAEINTR:
        text = "WSAEINTR";
        break;
    case WSAEBADF:
        text = "WSAEBADF";
        break;
    case WSAEACCES:
        text = "WSAEACCES";
        break;
    case WSAEFAULT:
        text = "WSAEFAULT";
        break;
    case WSAEINVAL:
        text = "WSAEINVAL";
        break;
    case WSAEMFILE:
        text = "WSAEMFILE";
        break;
    case WSAEWOULDBLOCK:
        text = "WSAEWOULDBLOCK";
        break;
    case WSAEINPROGRESS:
        text = "WSAEINPROGRESS";
        break;
    case WSAEALREADY:
        text = "WSAEALREADY";
        break;
    case WSAENOTSOCK:
        text = "WSAENOTSOCK";
        break;
    case WSAEDESTADDRREQ:
        text = "WSAEDESTADDRREQ";
        break;
    case WSAEMSGSIZE:
        text = "WSAEMSGSIZE";
        break;
    case WSAEPROTOTYPE:
        text = "WSAEPROTOTYPE";
        break;
    case WSAENOPROTOOPT:
        text = "WSAENOPROTOOPT";
        break;
    case WSAEPROTONOSUPPORT:
        text = "WSAEPROTONOSUPPORT";
        break;
    case WSAESOCKTNOSUPPORT:
        text = "WSAESOCKTNOSUPPORT";
        break;
    case WSAEOPNOTSUPP:
        text = "WSAEOPNOTSUPP";
        break;
    case WSAEPFNOSUPPORT:
        text = "WSAEPFNOSUPPORT";
        break;
    case WSAEAFNOSUPPORT:
        text = "WSAEAFNOSUPPORT";
        break;
    case WSAEADDRINUSE:
        text = "WSAEADDRINUSE";
        break;
    case WSAEADDRNOTAVAIL:
        text = "WSAEADDRNOTAVAIL";
        break;
    case WSAENETDOWN:
        text = "WSAENETDOWN";
        break;
    case WSAENETUNREACH:
        text = "WSAENETUNREACH";
        break;
    case WSAENETRESET:
        text = "WSAENETRESET";
        break;
    case WSAECONNABORTED:
        text = "WSAECONNABORTED";
        break;
    case WSAECONNRESET:
        text = "WSAECONNRESET";
        break;
    case WSAENOBUFS:
        text = "WSAENOBUFS";
        break;
    case WSAEISCONN:
        text = "WSAEISCONN";
        break;
    case WSAENOTCONN:
        text = "WSAENOTCONN";
        break;
    case WSAESHUTDOWN:
        text = "WSAESHUTDOWN";
        break;
    case WSAETOOMANYREFS:
        text = "WSAETOOMANYREFS";
        break;
    case WSAETIMEDOUT:
        text = "WSAETIMEDOUT";
        break;
    case WSAECONNREFUSED:
        text = "WSAECONNREFUSED";
        break;
    case WSAELOOP:
        text = "WSAELOOP";
        break;
    case WSAENAMETOOLONG:
        text = "WSAENAMETOOLONG";
        break;
    case WSAEHOSTDOWN:
        text = "WSAEHOSTDOWN";
        break;
    case WSAEHOSTUNREACH:
        text = "WSAEHOSTUNREACH";
        break;
    case WSAENOTEMPTY:
        text = "WSAENOTEMPTY";
        break;
    case WSAEPROCLIM:
        text = "WSAEPROCLIM";
        break;
    case WSAEUSERS:
        text = "WSAEUSERS";
        break;
    case WSAEDQUOT:
        text = "WSAEDQUOT";
        break;
    case WSAESTALE:
        text = "WSAESTALE";
        break;
    case WSAEREMOTE:
        text = "WSAEREMOTE";
        break;
    case WSASYSNOTREADY:
        text = "WSASYSNOTREADY";
        break;
    case WSAVERNOTSUPPORTED:
        text = "WSAVERNOTSUPPORTED";
        break;
    case WSANOTINITIALISED:
        text = "WSANOTINITIALISED";
        break;
    case WSAEDISCON:
        text = "WSAEDISCON";
        break;
    case WSAENOMORE:
        text = "WSAENOMORE";
        break;
    case WSAECANCELLED:
        text = "WSAECANCELLED";
        break;
    case WSAEINVALIDPROCTABLE:
        text = "WSAEINVALIDPROCTABLE";
        break;
    case WSAEINVALIDPROVIDER:
        text = "WSAEINVALIDPROVIDER";
        break;
    case WSAEPROVIDERFAILEDINIT:
        text = "WSAEPROVIDERFAILEDINIT";
        break;
    case WSASYSCALLFAILURE:
        text = "WSASYSCALLFAILURE";
        break;
    case WSASERVICE_NOT_FOUND:
        text = "WSASERVICE_NOT_FOUND";
        break;
    case WSATYPE_NOT_FOUND:
        text = "WSATYPE_NOT_FOUND";
        break;
    case WSA_E_NO_MORE:
        text = "WSA_E_NO_MORE";
        break;
    case WSA_E_CANCELLED:
        text = "WSA_E_CANCELLED";
        break;
    case WSAEREFUSED:
        text = "WSAEREFUSED";
        break;
    }
    ECBase::ECString::Format(&text, L"WinSockError: %i (%ls)", error, text.c_str());
}

} // namespace Network

// From src/Network/0x00A45320_CNetLayerInternal_ConnectTcpSocket.cpp
// FUNCTION: 0x00A45320
int CNetLayerInternal::ConnectTcpSocket(unsigned int index, void *host, int port)
{
    if (tcpStates[index] == 1 || index > 8)
    {
        return 0;
    }
    hostent *he = gethostbyname(((ECBase::ECString *)host)->ToNarrow().c_str());
    if (he == 0)
    {
        return 0;
    }
    SOCKET s = socket(2, 1, 6);
    if (s == (SOCKET)-1)
    {
        return 0;
    }
    sockaddr sa;
    sa.sa_family = 2;
    *(unsigned int *)&sa.sa_data[2] = *(unsigned int *)*he->h_addr_list;
    *(unsigned short *)&sa.sa_data[0] = htons((u_short)port);
    int c = connect(s, &sa, 16);
    if (c == -1)
    {
        return 0;
    }
    tcpSockets[index] = s;
    tcpStates[index] = 1;
    return 1;
}

// From src/Network/0x00A45440_CNetLayerInternal_SetResolvedHost.cpp
// FUNCTION: 0x00A45440
void CNetLayerInternal::SetResolvedHost(void *hostent)
{
    resolveMutex.Lock(-1);
    resolveFinished = 1;
    if (hostent != 0)
    {
        resolveSucceeded = 1;
        memset(resolvedWords, 0, sizeof(resolvedWords));
        memcpy(&resolvedWords[1], *((struct hostent *)hostent)->h_addr_list, ((struct hostent *)hostent)->h_length);
        resolveMutex.Unlock();
        return;
    }
    resolveSucceeded = 0;
    Network::FormatLastWinSockError();
    resolveMutex.Unlock();
}

unsigned int CNetLayerInternal::GetUdpSocket()
{
    return sockets[3];
}

// CNetLayerInternal / CNetLayerWindow timeout and sequence constants (GOG .rdata 0x00B58E7C..0x00B58EB3, 56 B).
// Defined after the methods above so VC8 keeps loading DAT_00B58EA8 from .rdata rather than folding it.
extern const unsigned int DAT_00B58E7C = 0x0000FFFFU;
extern const unsigned int DAT_00B58E80 = 16U;
extern const unsigned int DAT_00B58E84 = 0xFFFFDFFFU;
extern const unsigned int DAT_00B58E88 = 3500U;
extern const unsigned int DAT_00B58E8C = 2000U;
extern const unsigned int DAT_00B58E90 = 500U;
extern const unsigned int DAT_00B58E94 = 150U;
extern const unsigned int DAT_00B58E98 = 300U;
extern const unsigned int DAT_00B58E9C = 60000U;
extern const unsigned int DAT_00B58EA0 = 2U;
extern const unsigned int DAT_00B58EA4 = 100U;
extern const unsigned short DAT_00B58EA8 = 0xFFFF;
extern const unsigned char DAT_00B58EAA = 0xFF;
extern const unsigned int DAT_00B58EAC = 256U;
extern const unsigned int DAT_00B58EB0 = 64U;
