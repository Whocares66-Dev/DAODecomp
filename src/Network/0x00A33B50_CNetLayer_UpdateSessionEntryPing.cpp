typedef unsigned long DWORD;
extern "C" DWORD __stdcall GetTickCount(void);

class CNetLayerSessionListEntry {
public:
    int pad0[0x2c / 4];
    unsigned int pingSendTicks[4];
    unsigned int pingReplyTicks[4];
    int pad1[2];
    int pingStarted;
    unsigned int pingDeadlineTick;
    int pad2[(0x8c - 0x5c) / 4];
};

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
private:
    int pad0[(0x43170 - 4) / 4];
    int sessionListingActive;
    int pad1[(0x43188 - 0x43174) / 4];
    CNetLayerSessionListEntry* sessionEntries;
};

// FUNCTION: 0x00A33B50
int CNetLayer::UpdateSessionEntryPing(unsigned int index)
{
    if (sessionListingActive == 0)
        return 0;
    if (sessionEntries[index].pingStarted == 0) {
        unsigned int k = 0;
        sessionEntries[index].pingStarted = 1;
        for (k = 0; k < 4; k++) {
            if (k < 4) sessionEntries[index].pingSendTicks[k] = 0xffffffff;
            if (k < 4) sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
        }
        sessionEntries[index].pingDeadlineTick = 0xffffffff;
        return 1;
    }
    DWORD now = GetTickCount();
    for (unsigned int k = 0; k < 4; k++) {
        if (now > sessionEntries[index].pingDeadlineTick) {
            if (k < 4)
                sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
            RecordSessionEntryPing(index);
            UpdateSessionEntryPing(index);
        }
    }
    return 1;
}
