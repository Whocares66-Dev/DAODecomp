#include <windows.h>

void operator_delete(void* p);
namespace std {
struct string {
    int pad0; union { char inl[16]; void* ptr; } u; unsigned size, capacity;
    ~string() { if (capacity >= 16) operator_delete(u.ptr); capacity = 15; size = 0; u.inl[0] = 0; }
    const char* c_str() const { return capacity >= 16 ? (const char*)u.ptr : u.inl; }
};
struct wstring {
    int pad0;
    union { char inl[16]; void* ptr; } u;
    int size;
    int capacity;
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    string FUN_004C3AE0();
};
}

class CNetLayerInternal {
public:
    int ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* unused, unsigned int* outPort);
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

class CNetLayer {
public:
    virtual void vf0();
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
    virtual int StartSessionListing(int a0, int a1, void* a2, unsigned short a3, int a4, unsigned short a5, void* a6, unsigned short a7, void* a8, unsigned short a9, void* a10);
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

    int pad4;
    CNetLayerInternal* internal;
    int pad0c[(0x431b8 - 0xc) / 4];
    int joinInProgress;
    int pad431bc[(0x43224 - 0x431bc) / 4];
    unsigned short favoriteHostCount;
    unsigned short pad43226;
    std::wstring* favoriteHosts;
    unsigned short historyHostCount;
    unsigned short pad4322e;
    std::wstring* historyHosts;
    unsigned short buddyHostCount;
    unsigned short pad43236;
    std::wstring* buddyHosts;
};

// FUNCTION: 0x00A352D0
int CNetLayer::RegisterListedHostEndpoints(int listKind)
{
    struct { int result; std::wstring* list; unsigned count; } state;
    state.result = 0;
    struct { unsigned outPort; int outKind; std::wstring name; } parsed;

    unsigned count;
    std::wstring* list;
    if ((char)listKind == 1) {
        if (!(historyHostCount > 0)) goto done;
        {
            std::wstring temp("History");
            parsed.name = temp;
        }
        state.result = 1;
        count = historyHostCount;
        list = historyHosts;
    }
    else if ((char)listKind == 2) {
        if (!(favoriteHostCount > 0)) goto done;
        {
            std::wstring temp("Favorite");
            parsed.name = temp;
        }
        state.result = 1;
        count = favoriteHostCount;
        list = favoriteHosts;
    }
    else {
        if ((char)listKind != 3 || !(buddyHostCount > 0)) goto done;
        {
            std::wstring temp("Buddy");
            parsed.name = temp;
        }
        state.result = 1;
        count = buddyHostCount;
        list = buddyHosts;
    }

    if (joinInProgress == 0) {
        if (count > 0) {
            state.list = list;
            state.count = count;
            while (state.count > 0) {
                unsigned int* outAddress = (unsigned int*)operator_new(0x10);
                void* unused = operator_new(0x10);
                bool failed = internal->ParseAddressString((char*)state.list->FUN_004C3AE0().c_str(), &parsed.outKind, outAddress, unused, &parsed.outPort) == 0;
                if (!failed) {
                    FindOrAddEndpoint(parsed.outKind, outAddress, (int)unused, parsed.outPort);
                    operator_delete(outAddress);
                    operator_delete(unused);
                }
                state.list = (std::wstring*)((char*)state.list + 0x1c);
                --state.count;
            }
        }
    }

done:
    return state.result;
}
