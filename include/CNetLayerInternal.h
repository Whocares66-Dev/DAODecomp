#pragma once
#include <winsock2.h>
#include <string.h>
#include <stdio.h>
#include "Multithreading/Mutex.h"
#include "CNetLayerBufferPool.h"
namespace Multithreading
{
class ThreadManager;
}
namespace ECBase
{
class ECString;
}
struct Record
{
    unsigned int v[4];
};

class CNetLayerInternal
{
  public:
    CNetLayerInternal(void *owner);
    void StartWinSock();
    int IsSocketOpen(int kind);
    unsigned int GetBoundPort(int kind);
    int SendDatagram(int endpointId, void *data, unsigned int size, int kind, unsigned short port);
    int BeginReadDatagrams();
    int ReadNextDatagram(void *outSender, void *outData, void *outSize);
    int AdvanceDatagramRead();
    int EndReadDatagrams();
    int ParseAddressString(char *text, int *outKind, unsigned int *outAddress, void *unused, unsigned int *outPort);
    int FindOrAddEndpoint(int kind, void *address, int unused, unsigned int port);
    int GetEndpointPort(unsigned int endpointId);
    int GetEndpointAddress(unsigned int endpointId, int *outKind, void **outAddress, void *unused,
                           unsigned int *outPort);
    int FillLocalAddressList(int kind);
    int IsLocalAddress(int kind, void *address, int unused);
    int GetLocalAddressCount(int kind);
    int TouchEndpoint(unsigned int endpointId);
    void ClearEndpointPins();
    int SetEndpointPin(unsigned int endpointId, int pinned);
    void PurgeIdleEndpoints(unsigned int idleSeconds);
    void ReleaseTables();
    void QueueReceivedDatagram(void *data, int size, unsigned int endpointId);
    int IsEndpointAddressLocal(unsigned int endpointId);
    ~CNetLayerInternal();
    int CloseUdpSockets(int kind);
    int FindOrAddEndpoint(int kind, void *address, int unused, unsigned short port);
    int ReceiveDatagram(int kind, int socket, int unused, int consume);
    int PollResolveHost();
    void GetResolvedAddress(unsigned int *outAddress);
    void EndResolveHost();
    int ReceiveTcpSocket(int *socketIndex, char **buffer, int *size);
    int SendTcpSocket(unsigned int index, void *data, int size);
    int CloseTcpSocket(unsigned int index);
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
    void *GetEndpointAddressString(unsigned int endpointId);
    void *GetLocalHostAddressString();
    void *GetLocalAddressString(int kind, unsigned int index);
    void BeginResolveHost(const ECBase::ECString &host);
    int ConnectTcpSocket(unsigned int index, void *host, int port);
    void SetResolvedHost(void *hostent);
    unsigned int GetUdpSocket(); // folded getter of +0x10 (0x0041F050)
    int winsockStarted;                  // +0x0 own, 4 files [type?]; also: ? winsockStarted (own,
                                         // 3 files), int winsockStarted (structs.csv, 1 files)
    unsigned int sockets[8];             // +0x4 own, 3 files; also: int unk4 (own, 2 files),
                                         // int[64] sockets (own, 1 files); overlapped by
                                         // weaker: int unk8 +0x8, unsigned int socket10 +0x10
    unsigned int udpPort;                // +0x24 own, 5 files
    unsigned int udpSecondPort;          // +0x28 own, 4 files
    unsigned int endpointHighWater;      // +0x2C own, 2 files
    unsigned int endpointCapacity;       // +0x30 own, 12 files
    unsigned char *endpointKinds;        // +0x34 own, 9 files; also: void* endpointRecords (own, 2
                                         // files), uint8_t* endpointKinds (structs.csv, 1 files)
    unsigned int *endpointLastSeenTicks; // +0x38 own, 4 files; also: int unk38
                                         // (own, 3 files), unsigned int*
                                         // endpointPins (own, 2 files)
    sockaddr_in *endpointRecords;        // +0x3C own, 8 files; also: int
                                         // localAddressesFilled (own, 2 files)
    unsigned int *endpointPins;          // +0x40 own, 4 files; also: int localAddressCount (own, 2
                                         // files), void** endpointPins (own, 1 files)
    int localAddressesFilled;            // +0x44 own, 4 files; also: ? localAddressesFilled
                                         // (own, 1 files)
    int localAddressCount;               // +0x48 own, 4 files; also: ? localAddressCount (own,
                                         // 1 files)
    char pad_004C[0x4];                  // +0x4C unproven
    unsigned int localAddresses[511];    // +0x50 own, 1 files; also:
                                         // LocalAddressEntry[1] localAddresses (own,
                                         // 1 files), ? localAddresses (own, 1 files)
    Multithreading::Mutex endpointMutex; // +0x84C own, 2 files [width from tsv]
    CNetLayerBufferPool *bufferPool;     // +0x86C own, 8 files
    int reading;                         // +0x870 own, 5 files
    unsigned short readCurrentId;        // +0x874 own, 5 files; also: uint16_t
                                         // readCurrentId (structs.csv, 1 files)
    unsigned short readNextId;           // +0x876 own, 5 files; also: uint16_t readNextId
                                         // (structs.csv, 1 files)
    Multithreading::Mutex resolveMutex;  // +0x878 own, 7 files [width from tsv]
    void *resolveRequest;                // +0x898 own, 2 files
    char pad_089C[0x400];                // +0x89C unproven
    int resolving;                       // +0xC9C own, 3 files
    int resolveFinished;                 // +0xCA0 own, 5 files
    int resolveSucceeded;                // +0xCA4 own, 5 files
    union {
        Record resolvedRecord;
        unsigned int resolvedWords[4];
        struct
        {
            unsigned int unusedResolved;
            unsigned int resolvedAddress;
        };
    }; // +0xCA8 own, 1 files [width from tsv]; also: unsigned int[4]
       // resolvedRecord (own, 1 files), int unkCA8 (own, 1 files); overlapped by
       // weaker: unsigned int resolvedAddress +0xCAC
    char pad_0CB8[0x4];             // +0xCB8 unproven
    int listingHostIpv4Address;     // +0xCBC
    char pad_0CC0[0x8];             // +0xCC0 unproven
    unsigned short listingHostPort; // +0xCC8
    char pad_0CCA[0x2];             // +0xCCA unproven
    void *owner;                    // +0xCCC own, 2 files; also: NetHolder* owner (own, 1 files)
    unsigned int tcpSockets[8];     // +0xCD0 own, 4 files
    int tcpStates[8];               // +0xCF0 own, 4 files
    int openUdpFlag;                // +0xD10 own, 2 files
};
