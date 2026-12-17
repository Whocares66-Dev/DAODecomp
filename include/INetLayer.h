#pragma once
class CNetLayerPlayerInfo;
class CNetLayerSessionListEntry;
class CNetLayerSessionInfo;
struct hostent;

namespace ECBase
{
class ECString;
}

class CClientExoApp;

class INetLayer
{
  public:
    virtual ~INetLayer();
    virtual int Initialize(CClientExoApp *owner) = 0;
    virtual CClientExoApp *GetOwner() = 0;
    virtual int Shutdown() = 0;
    virtual int OpenUdpSockets(int kind, int secondPort, int port, int flag) = 0;
    virtual int CloseUdpSockets(int kind) = 0;
    virtual int StartSession(ECBase::ECString *name, unsigned int maxPlayers) = 0;
    virtual int HasPlayerPassword() = 0;
    virtual ECBase::ECString *GetPlayerPassword() = 0;
    virtual int SetPlayerPassword(const ECBase::ECString &password) = 0;
    virtual ECBase::ECString *GetGameMasterPassword() = 0;
    virtual int SetGameMasterPassword(const ECBase::ECString &password) = 0;
    virtual int EndSession() = 0;
    virtual int HasUsedConnection() = 0;
    virtual CNetLayerPlayerInfo *GetPlayerInfo(unsigned int index) = 0;
    virtual ECBase::ECString *GetConnectionAddressString(int connectionId) = 0;
    virtual int RemovePlayer(int playerId, int a2, int a3, int a4) = 0;
    virtual unsigned int GetStartMenuReturnArgument() = 0;
    virtual void SetStartMenuReturnArgument(unsigned int value) = 0;
    virtual int AllocateHostConnection() = 0;
    virtual int BeginResolveHost(ECBase::ECString *host, int seconds) = 0;
    virtual int PollResolveHost(unsigned int *outAddress) = 0;
    virtual int EndResolveHost() = 0;
    virtual int StartSessionListing(int pageSize, int kind, int *hostAddress, unsigned short hostPort, int value,
                                    unsigned short countA, ECBase::ECString *listA, unsigned short countB,
                                    ECBase::ECString *listB, unsigned short countC, ECBase::ECString *listC) = 0;
    virtual int KeepHostEndpointAlive() = 0;
    virtual int RegisterListedHostEndpoints(int listKind) = 0;
    virtual int HasSessionListEntries() = 0;
    virtual int StopSessionListing() = 0;
    virtual void ClearSessionList() = 0;
    virtual int JoinSession(unsigned int index, int a2, int a3, int a4, ECBase::ECString *password, int seconds, int a7,
                            int a8) = 0;
    virtual int UpdateSessionEntryPing(unsigned int index) = 0;
    virtual int RecordSessionEntryPing(unsigned int index) = 0;
    virtual int GetLocalAddressCount(int kind) = 0;
    virtual ECBase::ECString *GetLocalAddressString(int kind, unsigned int index) = 0;
    virtual int vfunction35(unsigned int index) = 0;
    virtual void SetSessionEntryMark(unsigned int index, int value) = 0;
    virtual unsigned int GetSessionPageFlag(unsigned int page) = 0;
    virtual void ClearSessionPageMarks(unsigned int page) = 0;
    virtual unsigned int GetMaxPlayers() = 0;
    virtual void SetMaxPlayers(unsigned int maxPlayers) = 0;
    virtual ECBase::ECString *GetSessionName() = 0;
    virtual ECBase::ECString &SetSessionName(const ECBase::ECString &name) = 0;
    virtual int GetLocalPort() = 0;
    virtual int GetSessionEntryPort(unsigned int index) = 0;
    virtual int FindOrAddEndpoint(int kind, const void *address, void *unused, unsigned int port) = 0;
    virtual CNetLayerSessionListEntry *GetSessionListEntry(unsigned int index) = 0;
    virtual int CancelJoin() = 0;
    virtual int GetJoinStatus() = 0;
    virtual int IsConnectedToHost() = 0;
    virtual int vfunction50(unsigned int code) = 0;
    virtual int DisconnectIfConnected() = 0;
    virtual int DisconnectFromHost() = 0;
    virtual int IsHostAddressLocal() = 0;
    virtual void ProcessDatagrams(unsigned int flush) = 0;
    virtual int SendMessage(int targetId, unsigned char *data, unsigned int size, unsigned int flags) = 0;
    virtual int SendDatagram(int endpointId, const void *data, unsigned int length, int kind, int port) = 0;
    virtual int Update(unsigned int mask) = 0;
    virtual int GetEndpointAddress(int endpointId, int *outKind, unsigned int **outAddress, int unused,
                                   unsigned int *outPort) = 0;
    virtual void QueueReceivedDatagram(const void *data, unsigned int size) = 0;
    virtual unsigned int vfunction60() = 0;
    virtual int ParseAddressString(const char *text, int *outKind, unsigned int *outAddress, void *unused,
                                   unsigned long *outPort) = 0;
    virtual ECBase::ECString *GetHostAddressPortString() = 0;
    virtual ECBase::ECString *GetLocalHostAddressString() = 0;
    virtual unsigned int GetUdpSocket() = 0;
    virtual void ReturnToStartMenu(int value) = 0;
    virtual void vf65(void *unused) = 0;
    virtual void vfunction67(unsigned short value) = 0;
    virtual unsigned short vfunction68() = 0;
    virtual int GetPlayerEndpointId(int playerIndex, int *outEndpointId) = 0;
    virtual unsigned int HasQueuedOutgoing() = 0;
    virtual int ConnectTcpSocket(int socketIndex, const ECBase::ECString *host, int port) = 0;
    virtual int ReceiveTcpSocket(int *socketIndex, char **buffer, int *length) = 0;
    virtual int SendTcpSocket(int socketIndex, const char *data, int length) = 0;
    virtual int CloseTcpSocket(int socketIndex) = 0;
    virtual int FormatSessionEntryString(int index, ECBase::ECString *buffer) = 0;
    virtual CNetLayerSessionInfo *GetJoinedSessionInfo() = 0;
    virtual int OpenUdpSocketsIfInitialized(int kind, int secondPort, int port, int flag) = 0;
    virtual int CloseUdpSocketsIfInitialized(int kind) = 0;
    virtual int ReceiveDatagram(int kind, unsigned int socket, int unused, int consume) = 0;
    virtual void SetResolvedHost(hostent *hostent) = 0;
};
