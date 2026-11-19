#include <windows.h>

extern int DAT_00B58E00;
unsigned long FUN_0041E870();

class CNetLayerInternal {
public:
    int pad0[0xcbc / 4];
    int field_cbc;
    int pad1[2];
    unsigned short field_cc8;
    int IsSocketOpen(int kind);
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

    void* owner;
    CNetLayerInternal* internal;
    int pad0[(0x43174 - 0xc) / 4];
    int sessionListingMode;
    int pad1;
    unsigned int lastKeepAliveTick;
    int pad2[(0x431b8 - 0x43180) / 4];
    int joinInProgress;
};

// FUNCTION: 0x00A33AB0
int CNetLayer::KeepHostEndpointAlive()
{
    char buf[16];
    unsigned int* local = (unsigned int*)buf;
    if (FUN_0041E870() - lastKeepAliveTick >= 3000) {
        if (joinInProgress == 0) {
            if (sessionListingMode == 1) {
                CNetLayerInternal* pi = internal;
                local[0] = pi->field_cbc;
                FindOrAddEndpoint(DAT_00B58E00, &local[0], 0, pi->field_cc8);
            } else {
                internal->IsSocketOpen(DAT_00B58E00);
            }
        }
        lastKeepAliveTick = FUN_0041E870();
    }
    return 1;
}
