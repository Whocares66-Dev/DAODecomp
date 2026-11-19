namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

class CNetLayer {
public:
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
};

// FUNCTION: 0x00A350B0
int CNetLayer::FormatSessionEntryString(int index, void* buffer)
{
    int* entry = (int*)GetSessionListEntry(index);
    if (entry != 0) {
        int text;
        if (*(unsigned int*)((char*)entry + 0x88) >= 8)
            text = entry[0x74 / 4];
        else
            text = (int)entry + 0x74;
        ECBase::ECString::Format(buffer, (unsigned short*)L"%ls", text);
        return 1;
    }
    return 0;
}
