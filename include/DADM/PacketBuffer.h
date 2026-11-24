#pragma once
#include <string.h>
#include "ECBase/ECString.h"
// The exe has the pool string's (pointer, count) constructor out of line (0x004C2540).
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const wchar_t* text, ECBase::PoolString::size_type count);
namespace std {
template<class T>
class deque {
public:
    void push_back(T* value);
    T pop_front_value();
    union { int unk[5]; struct { int pad[4]; unsigned int size; }; };
};
}

typedef unsigned int SOCKET;
struct sockaddr { short family; char data[14]; };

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
 PacketBuffer* packet; char unk158,unk159,unk15a,unk15b,unk15c,unk15d,unk15e,unk15f,unk160,unk161,unk162,unk163,unk164; char pad165[3]; std::deque<unsigned int> queue; char pad17c[8]; int unk184,unk188;
 void Update(); void HandleDisconnect(); bool ConnectControlSocket(); bool OpenHeartBeatSocket(); void CloseHeartBeatSocket(); void ShutdownHeartBeat(); void ProcessReceivedData(); void RequestOfferXml(); void RequestStoreOffersIfEnabled(); __declspec(noinline) bool IsIdle(); bool IsGameModePregame(); void StartQueuedDownloads(); void StartQueuedInstalls();
};
