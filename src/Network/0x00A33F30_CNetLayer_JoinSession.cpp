#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

// 0x0041E870 import thunk for KERNEL32.DLL::GetTickCount
unsigned int FUN_0041E870();

class CNetLayerSessionInfo {
public:
    int pad[0x78 / 4];
    CNetLayerSessionInfo();
    CNetLayerSessionInfo* AssignFromListEntry(void* entry);
};

class SessionListEntry {
public:
    int endpointId;
    int pad[0x88 / 4];
};

class CClientExoApp {
public:
    int pad[0x1e8 / 4];
    int field_0x1E8;
};

// keeps its own CNetLayer: C2440 'initializing' : cannot convert from 'void *' to 'CClientExoApp *'
class CNetLayer {
public:
    int JoinSession(unsigned int index, int a2, int a3, int a4, std::wstring* password, int seconds, int a7, int a8);
private:
    int pad0;
    CClientExoApp* owner;
    int pad8[(0x43188 - 8) / 4];
    SessionListEntry* sessionEntries;
    int pad4318c[(0x4319c - 0x4318c) / 4];
    unsigned int sessionEntryCount;
    int pad431a0[(0x431b4 - 0x431a0) / 4];
    int hostConnected;
    int joinInProgress;
    std::wstring joinPassword;
    int joinArg;
    int joinResultReady;
    int joinResult;
    int joinStatus;
    int field431e8;
    unsigned int joinEndpointId;
    unsigned int joinDeadlineTick;
    int pad431f4[(0x43208 - 0x431f4) / 4];
    int windowState1;
    int windowState2;
    int pad43210[(0x43244 - 0x43210) / 4];
    int field43244;
    int pad43248;
    CNetLayerSessionInfo* joinedSession;
};

// FUNCTION: 0x00A33F30
int CNetLayer::JoinSession(unsigned int index, int a2, int a3, int a4, std::wstring* password, int seconds, int a7, int a8)
{
    if (joinInProgress != 1) {
        if (index < sessionEntryCount) {
            CClientExoApp* app = owner;
            app->field_0x1E8 = 0;
            joinInProgress = 1;
            hostConnected = 0;
            windowState1 = 0;
            windowState2 = 0;
            field43244 = -1;
            joinPassword = *password;
            joinArg = a7;
            joinResultReady = 0;
            joinResult = 0;
            joinStatus = 0;
            field431e8 = 0;
            joinEndpointId = sessionEntries[index].endpointId;
            joinDeadlineTick = FUN_0041E870() + seconds * 1000;
            if (joinedSession == 0) {
                joinedSession = new CNetLayerSessionInfo();
            }
            joinedSession->AssignFromListEntry(&sessionEntries[index]);
            return 1;
        }
    }
    return 0;
}
