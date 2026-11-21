
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <string.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}
namespace Core {
template<class T> class ListQueue {
public:
    ListQueue(int alloc = 0);
    ~ListQueue() throw();
    int pad[0x3c / 4];
};
}

class CNetLayerWindow {
public:
    CNetLayerWindow();
    ~CNetLayerWindow();
    int pad[0x950 / 4];
};

class CNetLayerPlayerInfo {
public:
    CNetLayerPlayerInfo();
    ~CNetLayerPlayerInfo();
    int pad[0x100 / 4];
};

class INetLayer {
public:
    virtual ~INetLayer();
};

// keeps its own CNetLayer: DIFFERS 0x00a35520 CNetLayer::CNetLayer  (264 bytes, original 281)
class CNetLayer : public INetLayer {
public:
    CNetLayer();
    virtual ~CNetLayer();
    virtual int Initialize(void* owner);
    virtual void vf08();
    virtual int Shutdown();
    virtual int OpenUdpSockets(int kind, int arg2, int arg3, int port);
    virtual int CloseUdpSockets(int kind);
    virtual int StartSession(void* sessionName, unsigned int maxPlayers);
    virtual int HasPlayerPassword();
    virtual void* GetPlayerPassword();
    virtual int SetPlayerPassword(void* password);
    virtual void* GetGameMasterPassword();
    virtual int SetGameMasterPassword(void* password);
    virtual int EndSession();
    virtual int HasUsedConnection();
    virtual void* GetPlayerInfo(unsigned int index);
    virtual void* GetConnectionAddressString(int connectionId);
    virtual int RemovePlayer(int playerId, int a2, int a3, int a4);
    virtual unsigned int GetStartMenuReturnArgument();
    virtual void SetStartMenuReturnArgument(unsigned int value);
    virtual int AllocateHostConnection();
    virtual int BeginResolveHost(void* host, int seconds);
    virtual int PollResolveHost(void* outAddress);
    virtual int EndResolveHost();
    virtual int StartSessionListing(int pageSize, int kind, void* hostAddress, unsigned short hostPort, int value, unsigned short countA, void* listA, unsigned short countB, void* listB, unsigned short countC, void* listC);
    virtual int KeepHostEndpointAlive();
    virtual int RegisterListedHostEndpoints(int listKind);
    virtual int HasSessionListEntries();
    virtual int StopSessionListing();
    virtual void ClearSessionList();
    virtual int JoinSession(unsigned int index, int a2, int a3, int a4, void* password, int seconds, int a7, int a8);
    virtual int UpdateSessionEntryPing(unsigned int index);
    virtual int RecordSessionEntryPing(unsigned int index);
    virtual int GetLocalAddressCount(int kind);
    virtual void* GetLocalAddressString(int kind, unsigned int index);
    virtual int vfunction35(unsigned int index);
    virtual void SetSessionEntryMark(unsigned int index, int value);
    virtual unsigned int GetSessionPageFlag(unsigned int page);
    virtual void ClearSessionPageMarks(unsigned int page);
    virtual unsigned int GetMaxPlayers();
    virtual void SetMaxPlayers(unsigned int maxPlayers);
    virtual void* GetSessionName();
    virtual void* SetSessionName(void* name);
    virtual int GetLocalPort();
    virtual int GetSessionEntryPort(unsigned int index);
    virtual int FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port);
    virtual void* GetSessionListEntry(unsigned int index);
    virtual int CancelJoin();
    virtual int GetJoinStatus();
    virtual int IsConnectedToHost();
    virtual int vfunction50(unsigned int code);
    virtual int DisconnectIfConnected();
    virtual int DisconnectFromHost();
    virtual int IsHostAddressLocal();
    virtual int ProcessDatagrams(unsigned int flush);
    virtual int SendMessage(int targetId, void* data, unsigned int size, unsigned int flags);
    virtual int SendDatagram(int endpointId, void* data, unsigned int length, int kind, int port);
    virtual int Update(unsigned int mask);
    virtual int GetEndpointAddress(int endpointId, int* outKind, unsigned int** outAddress, int unused, unsigned int* outPort);
    virtual int QueueReceivedDatagram(void* data, unsigned int size);
    virtual unsigned int vfunction60();
    virtual int ParseAddressString(void* text, int* outKind, void* outAddress, void* arg4, void* outPort);
    virtual void* GetHostAddressPortString();
    virtual void* GetLocalHostAddressString();
    virtual int GetUdpSocket();
    virtual void ReturnToStartMenu(int value);
    virtual void vf104();
    virtual void vfunction67(unsigned short value);
    virtual unsigned short vfunction68();
    virtual int GetPlayerEndpointId(int playerIndex, int* outEndpointId);
    virtual unsigned int vfunction70();
    virtual int ConnectTcpSocket(int socketIndex, void* host, int port);
    virtual int ReceiveTcpSocket(void* socketIndex, void* buffer, void* length);
    virtual int SendTcpSocket(int socketIndex, void* data, int length);
    virtual int CloseTcpSocket(int socketIndex);
    virtual int FormatSessionEntryString(int index, void* buffer);
    virtual void* GetJoinedSessionInfo();
    virtual int OpenUdpSocketsIfInitialized(int kind, int a2, int port, int a4);
    virtual int CloseUdpSocketsIfInitialized(int kind);
    virtual int ReceiveDatagram(int kind, int socket, int unused, int consume);
    virtual void SetResolvedHost(void* hostent);

    void BuildCrc32Table() throw();

    int owner;
    int internal;
    int initialized;
    CNetLayerWindow windows[4];
    CNetLayerPlayerInfo players[4];
    int bufferPool;
    int bufferA[0x20000 / 4];
    int bufferB[0x20000 / 4];
    int pad42954[(0x43114 - 0x42954) / 4];
    int sessionOpen;
    std::wstring sessionName;
    std::wstring playerPassword;
    std::wstring gameMasterPassword;
    int pad4316c[(0x43188 - 0x4316c) / 4];
    int sessionEntries;
    int pad4318c[(0x4319c - 0x4318c) / 4];
    int sessionEntryCount;
    int pad431a0[(0x431bc - 0x431a0) / 4];
    std::wstring wstr431bc;
    int pad431d8[(0x43210 - 0x431d8) / 4];
    Core::ListQueue<int> sessionList;
    int joinedSession;
};

// FUNCTION: 0x00A35520
CNetLayer::CNetLayer()
{
    joinedSession = 0;
    initialized = 0;
    sessionEntries = 0;
    sessionEntryCount = 0;
    memset(bufferA, 0, 0x20000);
    memset(bufferB, 0, 0x20000);
    BuildCrc32Table();
}



