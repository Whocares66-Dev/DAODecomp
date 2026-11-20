// Candidate for 0x00A33C30 CNetLayer::RecordSessionEntryPing.

class CNetLayerSessionListEntry {
public:
    int pad0[0x2c / 4];
    unsigned int pingSendTicks[4];
    unsigned int pingReplyTicks[4];
    int pingTotal;
    unsigned int pingCount;
    int pingStarted;                    // 0x54
    unsigned int pingDeadlineTick;      // 0x58
    int pad1[(0x8c - 0x5c) / 4];
};

class INetLayer {
public:
    virtual ~INetLayer();
    virtual int Initialize(void* owner) = 0;
    virtual void vf08() = 0;
    virtual int Shutdown() = 0;
    virtual int OpenUdpSockets(int kind, int arg2, int arg3, int port) = 0;
    virtual int CloseUdpSockets(int kind) = 0;
    virtual int StartSession(void* sessionName, unsigned int maxPlayers) = 0;
    virtual int HasPlayerPassword() = 0;
    virtual void* GetPlayerPassword() = 0;
    virtual int SetPlayerPassword(void* password) = 0;
    virtual void* GetGameMasterPassword() = 0;
    virtual int SetGameMasterPassword(void* password) = 0;
    virtual int EndSession() = 0;
    virtual int HasUsedConnection() = 0;
    virtual void* GetPlayerInfo(unsigned int index) = 0;
    virtual void* GetConnectionAddressString(int connectionId) = 0;
    virtual int RemovePlayer(int playerId, int a2, int a3, int a4) = 0;
    virtual unsigned int GetStartMenuReturnArgument() = 0;
    virtual void SetStartMenuReturnArgument(unsigned int value) = 0;
    virtual int AllocateHostConnection() = 0;
    virtual int BeginResolveHost(void* host, int seconds) = 0;
    virtual int PollResolveHost(void* outAddress) = 0;
    virtual int EndResolveHost() = 0;
    virtual int StartSessionListing(int pageSize, int kind, void* hostAddress, unsigned short hostPort, int value, unsigned short countA, void* listA, unsigned short countB, void* listB, unsigned short countC, void* listC) = 0;
    virtual int KeepHostEndpointAlive() = 0;
    virtual int RegisterListedHostEndpoints(int listKind) = 0;
    virtual int HasSessionListEntries() = 0;
    virtual int StopSessionListing() = 0;
    virtual void ClearSessionList() = 0;
    virtual int JoinSession(unsigned int index, int a2, int a3, int a4, void* password, int seconds, int a7, int a8) = 0;
    virtual int UpdateSessionEntryPing(unsigned int index) = 0;
    virtual int RecordSessionEntryPing(unsigned int index) = 0;
    virtual int GetLocalAddressCount(int kind) = 0;
    virtual void* GetLocalAddressString(int kind, unsigned int index) = 0;
    virtual int vfunction35(unsigned int index) = 0;
    virtual void SetSessionEntryMark(unsigned int index, int value) = 0;
};

class CNetLayer : public INetLayer {
public:
    virtual int RecordSessionEntryPing(unsigned int index);
private:
    int pad0[(0x43188 - 4) / 4];
    CNetLayerSessionListEntry* sessionEntries;
    __forceinline unsigned int GetReply(unsigned int i, unsigned int k) {
        return k < 4 ? sessionEntries[i].pingReplyTicks[k] : 0xffffffff;
    }
    __forceinline unsigned int GetSend(unsigned int i, unsigned int k) {
        return k < 4 ? sessionEntries[i].pingSendTicks[k] : 0xffffffff;
    }
};

// FUNCTION: 0x00A33C30
int CNetLayer::RecordSessionEntryPing(unsigned int index_00)
{
    int k;
    for (k = 3; k >= 0; k--) {
        if (GetReply(index_00, k) == 0xffffffff)
            goto clear;
    }

    for (k = 3; k >= 0; k--) {
        int d;
        if (GetReply(index_00, k) < GetSend(index_00, k))
            d = 10;
        else
            d = GetReply(index_00, k) - GetSend(index_00, k);
        CNetLayerSessionListEntry* e = &sessionEntries[index_00];
        e->pingTotal += d;
        e->pingCount += 1;
        SetSessionEntryMark(index_00, 1);
    }

clear:
    for (int j = 0; j < 4; j++) {
        if ((unsigned int)j < 4) sessionEntries[index_00].pingSendTicks[j] = 0xffffffff;
        if ((unsigned int)j < 4) sessionEntries[index_00].pingReplyTicks[j] = 0xffffffff;
    }
    sessionEntries[index_00].pingDeadlineTick = 0xffffffff;
    sessionEntries[index_00].pingStarted = 0;
    return 1;
}
