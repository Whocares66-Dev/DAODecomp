#pragma once
#include <string.h>
#include "ECBase/ECString.h"
// The exe has the pool string's (pointer, count) constructor out of line (0x004C2540).
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const wchar_t* text, ECBase::PoolString::size_type count);
#include "ECBase/ECDeque.h"
// The exe calls the queue's push_back and the engine's PopFront out of line.
namespace std { template<> void deque<unsigned int>::push_back(const unsigned int&); }
template<> unsigned int ECBase::ECDeque<unsigned int>::PopFront();

#include <windows.h>  // SOCKET, sockaddr and the socket calls (winsock.h)
#include "ECBase/ECDynArray.h"

struct OnlineRec24;  // HttpManager.h

class DADM {
public:
class PacketBuffer {
public:
    PacketBuffer() throw();
    ~PacketBuffer() throw();
    unsigned int Size() const { return size - unk4 + unk0; }
    void Free();
    unsigned int ReadDword();
    unsigned char ReadByte();
    void ReadWChars(void* dest, unsigned int count);
    void WriteDword(unsigned int value);
    void WriteByte(unsigned char value);
    void WriteBytes(void* src, unsigned int length);
    void WriteWChars(void* src, unsigned int count);
    bool Allocate(unsigned int size);
    PacketBuffer* Append(void* data, unsigned int length);
    ECBase::PoolString* ReadWString(ECBase::PoolString* out);
    void WriteWString(const ECBase::PoolString& str);
    union { int unk0; void* data; };
    union { unsigned char* cursor; unsigned int* dwordCursor; int unk4; };
    union { int unk8; unsigned int size; };
    union { int consumed; int count; int unkC; };
};
// 0x60 bytes: ctor 0x004A4C70 builds the strings at +8/+0x24/+0x40 (ECString() 0x004C0D90), dtor 0x004A5310;
// RemoveContentEntry 0x004A63D0 matches requestId at +4.
class ContentEntry {
public:
    ContentEntry();
    ~ContentEntry();
    int unk0;
    int requestId;
    ECBase::ECString name08;
    ECBase::ECString name24;
    ECBase::ECString name40;
    int unk5C;
};
// 0x5C bytes: ctor 0x004A5530, dtor 0x004A5380; FindMessageByRequestId 0x004A5BA0 reads requestId at +0,
// StartQueuedDownloads 0x004A8440 the state at +0x58.
class MessageEntry {
public:
    MessageEntry();
    ~MessageEntry();
    int requestId;
    ECBase::ECString name4;
    ECBase::ECString name20;
    ECBase::ECString name3c;
    int state;
};
// 0x70 bytes: four strings (ctor 0x004A5470, dtor 0x004A53F0); AddRequestsForOfferEntries 0x004A8BC0 passes all four.
class OfferEntry {
public:
    OfferEntry();
    ~OfferEntry();
    ECBase::ECString first;
    ECBase::ECString second;
    ECBase::ECString third;
    ECBase::ECString fourth;
};
    bool ProcessPacket();
    bool RequestFullStatus();
    void ClearMessageEntries();
    bool SendToControlSocket(void* data, unsigned int length);
    bool SendConfiguration(const ECBase::PoolString& idString);
    bool QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag);
 char pad0[0x1c];
 int state; unsigned char unk20, unk21; char pad22[2];
 SOCKET heartBeatSocket;
 sockaddr address; int addressLen; char heartbeat[12];
 SOCKET controlSocket; char recvBuffer[256]; unsigned int unk14c; char unk150; char pad151[3];
 PacketBuffer* packet; char unk158,unk159,unk15a,unk15b,unk15c,unk15d,unk15e,unk15f,unk160,unk161,unk162,unk163,unk164; char pad165[3]; ECBase::ECDeque<unsigned int> queue;
 // The DADM ctor 0x004A69B0 reads them from DAUGameTCPPort / DAUGameUDPPort (defaults 8000 / 8001).
 unsigned int tcpPort, udpPort; int unk184,unk188;
 ECBase::ECDynArray<ContentEntry*> contentEntries;  // +0x18c (RemoveContentEntry 0x004A63D0)
 ECBase::ECDynArray<MessageEntry*> messages;        // +0x19c (FindMessageByRequestId 0x004A5BA0)
 ECBase::ECDynArray<OfferEntry*> offers;            // +0x1ac (AddRequestsForOfferEntries 0x004A8BC0)
 void CloseControlSocket(); void BeginContentEvent(bool installed); MessageEntry* FindMessageByRequestId(int id);
 void RemoveContentEntry(int requestId, int kind); bool QueueCommand5(int value); bool QueueCommand8(int value, void* unused, bool flag);
 bool QueueCommand10(int value, int unused); void Shutdown(); void ClearContentEntries(); bool QueueStartServiceTask();
 void RequestDownloadOf(void* message); bool AddOfferRequest(void* s1, void* s2, void* s3, void* s4, bool flag);
 void AddRequestsForOfferEntries(); void AddRequestsForStoreOffers(); bool ParseOfferXmlQueryResponse(ECBase::ECString* xmlText);
 void HandleOfferResponses(ECBase::ECDynArray<OnlineRec24>* responses);
 void Update(); void HandleDisconnect(); bool ConnectControlSocket(); bool OpenHeartBeatSocket(); void CloseHeartBeatSocket(); void ShutdownHeartBeat(); void ProcessReceivedData(); void RequestOfferXml(); void RequestStoreOffersIfEnabled(); __declspec(noinline) bool IsIdle(); bool IsGameModePregame(); void StartQueuedDownloads(); void StartQueuedInstalls();
};
