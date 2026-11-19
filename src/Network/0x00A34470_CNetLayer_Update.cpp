class CNetLayerInternal;

unsigned int FUN_0041E870();

class INetLayer {
public:
    virtual ~INetLayer() {}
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
    virtual int vf5C() = 0;
    virtual int KeepHostEndpointAlive() = 0;
    virtual int RegisterListedHostEndpoints(int listKind) = 0;
    virtual int vf68() = 0;
    virtual int StopSessionListing() = 0;
    virtual void ClearSessionList() = 0;
    virtual int JoinSession(unsigned int index, int a2, int a3, int a4, void* password, int seconds, int a7, int a8) = 0;
    virtual int UpdateSessionEntryPing(unsigned int index) = 0;
    virtual int RecordSessionEntryPing(unsigned int index) = 0;
    virtual int GetLocalAddressCount(int kind) = 0;
    virtual void* GetLocalAddressString(int kind, unsigned int index) = 0;
    virtual int vfunction35(unsigned int index) = 0;
    virtual void SetSessionEntryMark(unsigned int index, int value) = 0;
    virtual unsigned int GetSessionPageFlag(unsigned int page) = 0;
    virtual void ClearSessionPageMarks(unsigned int page) = 0;
    virtual unsigned int GetMaxPlayers() = 0;
    virtual void SetMaxPlayers(unsigned int maxPlayers) = 0;
    virtual void* GetSessionName() = 0;
    virtual void* SetSessionName(void* name) = 0;
    virtual int GetLocalPort() = 0;
    virtual int GetSessionEntryPort(unsigned int index) = 0;
    virtual int FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port) = 0;
    virtual void* GetSessionListEntry(unsigned int index) = 0;
    virtual int CancelJoin() = 0;
    virtual int GetJoinStatus() = 0;
    virtual int IsConnectedToHost() = 0;
    virtual int vfunction50(unsigned int code) = 0;
    virtual int DisconnectIfConnected() = 0;
    virtual int DisconnectFromHost() = 0;
    virtual int IsHostAddressLocal() = 0;
    virtual int ProcessDatagrams(unsigned int flush) = 0;
    virtual int SendMessage(int targetId, void* data, unsigned int size, unsigned int flags) = 0;
    virtual int SendDatagram(int endpointId, void* data, unsigned int length, int kind, int port) = 0;
    virtual int Update(unsigned int mask) = 0;
};

class CNetLayerWindow {
public:
    int unk0;
    int unk4;
    int state8;
    char pad[0x950 - 0xC];
    int HasQueuedOutgoing();
    int Service(unsigned int code);
};

class CNetLayer : public INetLayer {
public:
    int Update(unsigned int mask);
    int PollJoin();
    int PurgeStaleEndpoints();
    void* owner;
    CNetLayerInternal* internal;
    int initialized;
    CNetLayerWindow windows[4];
    char pad2550[0x43170 - 0x2550];
    int sessionListingActive;
    int sessionListingMode;
    int unk43178;
    unsigned int lastKeepAliveTick;
    unsigned int lastListingPollTick;
    unsigned int lastEndpointPurgeTick;
    char pad43188[0x431b8 - 0x43188];
    int joinInProgress;
    char pad431bc[0x43224 - 0x431bc];
    unsigned short favoriteHostCount;
    unsigned short pad43226;
    void* favoriteHosts;
    unsigned short historyHostCount;
    unsigned short pad4322e;
    void* historyHosts;
    unsigned short buddyHostCount;
    unsigned short pad43236;
    void* buddyHosts;
    unsigned int highestWindowIndex;
    char pad43240[0x43248 - 0x43240];
    int anyWindowHasQueuedOutgoing;
};

// FUNCTION: 0x00A34470
int CNetLayer::Update(unsigned int mask)
{
    int one = 1;
    if (mask == 0x400000) {
        if (sessionListingActive == one) {
            KeepHostEndpointAlive();
            if (FUN_0041E870() - lastListingPollTick >= 10000) {
                lastListingPollTick = FUN_0041E870();
                if (historyHostCount > 0 && historyHosts != 0)
                    RegisterListedHostEndpoints(1);
                if (favoriteHostCount > 0 && favoriteHosts != 0)
                    RegisterListedHostEndpoints(2);
                if (buddyHostCount > 0 && buddyHosts != 0)
                    RegisterListedHostEndpoints(3);
            }
        }
        if (joinInProgress == one) {
            if (PollJoin() == 0)
                CancelJoin();
        }
    } else if (mask == 0x800000) {
        if (FUN_0041E870() - lastEndpointPurgeTick >= 30000) {
            lastEndpointPurgeTick = FUN_0041E870();
            PurgeStaleEndpoints();
        }
    }
    anyWindowHasQueuedOutgoing = 0;
    unsigned int i = 0;
    CNetLayerWindow* w = windows;
    do {
        if (w->state8 == one) {
            if (w->HasQueuedOutgoing() == one)
                anyWindowHasQueuedOutgoing = one;
            w->Service(mask);
        }
        i = i + one;
        w = (CNetLayerWindow*)((char*)w + 0x950);
    } while (i <= highestWindowIndex);
    return 1;
}
