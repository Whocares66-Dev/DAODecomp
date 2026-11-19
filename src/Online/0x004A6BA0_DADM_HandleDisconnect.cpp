namespace ECBase {
template<class T>
class ECDynArray {
public:
    void Clear(bool release);
    void DeleteAll(bool freeStorage);
    int unk[4];
};
}

namespace Stub {
bool ReturnFalse();
class Obj {
public:
    void* GetAddress_0xC();
};
}

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

namespace ECResMan {
struct ResMan {
    int count;
};
ResMan* __cdecl Manager();
}

class ContentManager {
public:
    void MarkProgressDirty();
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    struct MessageEntry;
    void CloseControlSocket();
    void HandleDisconnect();
    char pad0[0x1c];
    int unk1C;
    char unk20;
    unsigned char unk21;
    char pad1[0x184 - 0x22];
    int unk184;
    char pad2[0x19c - 0x188];
    ECBase::ECDynArray<MessageEntry*> messages;
};

// FUNCTION: 0x004A6BA0
void DADM::HandleDisconnect()
{
    unk184 = unk184 + 1;
    if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
        ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\DADM.cpp", 0x241, 0xe, L"Disconnected from DADM Control Server!");
    }
    CloseControlSocket();
    unk1C = 3;
    messages.Clear(false);
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = f->contentManager;
        if (cm != 0) {
            Stub::Obj* s = (Stub::Obj*)((char*)cm + 0xa4);
            ((ECBase::ECDynArray<void*>*)s->GetAddress_0xC())->DeleteAll(false);
            typedef void (__thiscall *VFn)(void*);
            ((VFn)(*(int**)s)[9])(s);
            cm->MarkProgressDirty();
        }
    }
    if (ECResMan::Manager() != 0) {
        int n = ECResMan::Manager()->count;
        while (0 < n) {
            ECResMan::Manager()->count += -1;
            n = ECResMan::Manager()->count;
        }
    }
    unk21 = 0;
}
