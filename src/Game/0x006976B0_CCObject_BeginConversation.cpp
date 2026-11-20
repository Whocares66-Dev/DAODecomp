namespace std {
class wstring {
public:
    wchar_t buf[8];
    int size;
    int res;
    char alloc;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class ResRef {
public:
    void ToString(void* outString);
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class GameModeController {
public:
    void SetGameMode(int mode, int flag, void* dialog);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class GameModeDialogData {
public:
    static void* Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force);
};

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr4;
    char pad1[0x2c5 - 5];
    unsigned char active;
    char pad2[0x3d8 - 0x2c6];
    ResRef resRef;
    int ForScript_IsDead();
    unsigned char BeginConversation(unsigned int targetId, const std::wstring* dialogName);
};

// FUNCTION: 0x006976B0
unsigned char CCObject::BeginConversation(unsigned int targetId, const std::wstring* dialogName)
{
    if (active != 0) {
        if (ForScript_IsDead() == 0) {
            std::wstring local;
            if (dialogName->res == 0) {
                resRef.ToString(&local);
            } else {
                local = *dialogName;
            }
            unsigned int owner = attr4.Get();
            void* dlg = GameModeDialogData::Create(owner, targetId, &local, 0);
            if (dlg != 0) {
                GameModeController* ctrl = g_clientExoApp->gameModeController;
                ctrl->SetGameMode(4, 1, dlg);
                return 1;
            }
        }
    }
    return 0;
}
