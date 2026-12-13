#pragma once
#include <winsock2.h>
#include <string.h>
#include <stdio.h>
#include "Multithreading/Mutex.h"
#include "CNetLayerBufferPool.h"
namespace ECBase
{
class ECString;
}
class CClientExoApp;
class CNetLayerInternal
{
  public:
    CNetLayerInternal(CClientExoApp *owner);
    void StartWinSock();
    int IsSocketOpen(int kind);
    unsigned int GetBoundPort(int kind);
    int SendDatagram(int endpointId, const void *data, unsigned int size, int kind, unsigned short port);
    int BeginReadDatagrams();
    int ReadNextDatagram(unsigned int *outSender, void **outData, unsigned int *outSize);
    int AdvanceDatagramRead();
    int EndReadDatagrams();
    int ParseAddressString(const char *text, int *outKind, unsigned int *outAddress, void *unused,
                           unsigned long *outPort);
    int FindOrAddEndpoint(int kind, const void *address, void *unused, unsigned int port);
    int GetEndpointPort(unsigned int endpointId);
    int GetEndpointAddress(unsigned int endpointId, int *outKind, unsigned int **outAddress, int unused,
                           unsigned int *outPort);
    int FillLocalAddressList(int kind);
    int IsLocalAddress(int kind, const in_addr &address, int unused);
    int GetLocalAddressCount(int kind);
    int TouchEndpoint(unsigned int endpointId);
    void ClearEndpointPins();
    int SetEndpointPin(unsigned int endpointId, int pinned);
    void PurgeIdleEndpoints(unsigned int idleSeconds);
    void ReleaseTables();
    void QueueReceivedDatagram(const void *data, int size, unsigned int endpointId);
    int IsEndpointAddressLocal(unsigned int endpointId);
    ~CNetLayerInternal();
    int CloseUdpSockets(int kind);
    int ReceiveDatagram(int kind, SOCKET socket, int unused, int consume);
    int PollResolveHost();
    void GetResolvedAddress(unsigned int *outAddress);
    void EndResolveHost();
    int ReceiveTcpSocket(int *socketIndex, char **buffer, int *size);
    int SendTcpSocket(unsigned int index, const char *data, int size);
    int CloseTcpSocket(unsigned int index);
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
    ECBase::ECString *GetEndpointAddressString(unsigned int endpointId);
    ECBase::ECString *GetLocalHostAddressString();
    ECBase::ECString *GetLocalAddressString(int kind, unsigned int index);
    void BeginResolveHost(const ECBase::ECString &host);
    int ConnectTcpSocket(unsigned int index, const ECBase::ECString *host, int port);
    void SetResolvedHost(hostent *hostent);
    SOCKET GetUdpSocket();               // folded getter of +0x10 (0x0041F050)
    int winsockStarted;                  // +0x0
    SOCKET sockets[8];                   // +0x4
    unsigned int udpPort;                // +0x24
    unsigned int udpSecondPort;          // +0x28
    unsigned int endpointHighWater;      // +0x2C
    unsigned int endpointCapacity;       // +0x30
    unsigned char *endpointKinds;        // +0x34
    unsigned int *endpointLastSeenTicks; // +0x38
    sockaddr_in *endpointRecords;        // +0x3C
    unsigned int *endpointPins;          // +0x40
    int localAddressesFilled;            // +0x44
    int localAddressCount;               // +0x48
    sockaddr_in localAddresses[128];     // +0x4C
    Multithreading::Mutex endpointMutex; // +0x84C
    CNetLayerBufferPool *bufferPool;     // +0x86C
    int reading;                         // +0x870
    unsigned short readCurrentId;        // +0x874
    unsigned short readNextId;           // +0x876
    Multithreading::Mutex resolveMutex;  // +0x878
    HANDLE resolveRequest;               // +0x898
    char pad_089C[0x400];                // +0x89C unproven
    int resolving;                       // +0xC9C
    int resolveFinished;                 // +0xCA0
    int resolveSucceeded;                // +0xCA4
    sockaddr_in resolvedRecord;          // +0xCA8
    char pad_0CB8[0x4];                  // +0xCB8 unproven
    int listingHostIpv4Address;          // +0xCBC
    char pad_0CC0[0x8];                  // +0xCC0 unproven
    unsigned short listingHostPort;      // +0xCC8
    char pad_0CCA[0x2];                  // +0xCCA unproven
    CClientExoApp *owner;                // +0xCCC
    SOCKET tcpSockets[8];                // +0xCD0
    int tcpStates[8];                    // +0xCF0
    int openUdpFlag;                     // +0xD10

  private:
    // WinSock takes sockaddr pointers for both input and output IPv4 records.
    static sockaddr *SocketAddress(sockaddr_in &address)
    {
        return reinterpret_cast<sockaddr *>(&address);
    }
};
