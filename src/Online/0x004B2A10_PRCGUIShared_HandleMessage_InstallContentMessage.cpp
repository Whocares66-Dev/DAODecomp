// Candidate for 0x004B2A10 PRCGUIShared::HandleMessage_InstallContentMessage.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage() : Messages::Message() {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};
}

class DADM {
public:
    void RestartToInstall();
};

class OnlineFeatures {
public:
    char pad0[0x6d2c];
    DADM dadm;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class PRCGUIShared {
public:
    char pad0[0x58];
    unsigned char flag58;
    bool HandleMessage_InstallContentMessage(void* message);
};

// FUNCTION: 0x004B2A10
bool PRCGUIShared::HandleMessage_InstallContentMessage(void* message)
{
    if (g_clientExoApp != 0) {
        void* guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0) {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, guiSystem);
            if (*((unsigned char*)message + 4) != 0) {
                if (EclipseGame::Get() != 0) {
                    EclipseGame* game = EclipseGame::Get();
                    OnlineFeatures* of = game->GetOnlineFeatures();
                    if (&of->dadm != 0) {
                        of->dadm.RestartToInstall();
                    }
                }
            } else {
                flag58 = 0;
            }
        }
    }
    return true;
}
