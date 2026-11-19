// Candidate for 0x0061AFD0 GUI::GUILogin::HandleMessage_HandleOptionChangesMessage.

class OnlineFeatures {
public:
    char pad0[0xdc];
    unsigned char unkDC;
    void BeginConnect();
    void Disconnect();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace Stub {
    class Byte {
    public:
        char GetByte_0xC();
    };
}

class ClientOptions {
public:
    char pad0[0x250];
    Stub::Byte opt250;
};

extern ClientOptions* g_ClientOptions;

namespace GUI {
class GUILogin {
public:
    bool HandleMessage_HandleOptionChangesMessage(void* message);
};
}

// FUNCTION: 0x0061AFD0
bool GUI::GUILogin::HandleMessage_HandleOptionChangesMessage(void* message) {
    if (g_ClientOptions->opt250.GetByte_0xC()) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* features = game->GetOnlineFeatures();
        if (features->unkDC == 0) {
            game = EclipseGame::Get();
            features = game->GetOnlineFeatures();
            features->BeginConnect();
        }
    }
    if (!g_ClientOptions->opt250.GetByte_0xC()) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* features = game->GetOnlineFeatures();
        if (features->unkDC != 0) {
            game = EclipseGame::Get();
            features = game->GetOnlineFeatures();
            features->Disconnect();
        }
    }
    return true;
}
