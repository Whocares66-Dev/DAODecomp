// Candidate for 0x00480FB0 OnlineFeatures::OnLoginFailed.

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int code, int arg1, int arg2);
};

class GUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUILogin* GetLoginScreen(int id);
};
}

struct CClientExoApp {
    char pad0[0x158];
    GUI::GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace Gff4 {
class File {
public:
    void GetRootRef(void* out);
};
}

namespace Fesl {
class ConnectionListener {
public:
    virtual void vf00() = 0;
    virtual void OnLoginSuccess(void* name) = 0;
    virtual void vf08() = 0;
    virtual void OnAuthNotReady() = 0;
    virtual void OnConnectionClosed() = 0;
    virtual void OnDisconnected(int errorCode) = 0;
    virtual void vf18() = 0;
    virtual void OnConnectionLost(int code) = 0;
    virtual void OnTermsOfServiceError(int code) = 0;
    virtual void OnLoginFailed(int code, int arg1, int arg2) = 0;
};
}

class OnlineFeatures : public Fesl::ConnectionListener {
public:
    virtual void vf00();
    virtual void OnLoginSuccess(void* name);
    virtual void vf08();
    virtual void OnAuthNotReady();
    virtual void OnConnectionClosed();
    virtual void OnDisconnected(int errorCode);
    virtual void vf18();
    virtual void OnConnectionLost(int code);
    virtual void OnTermsOfServiceError(int code);
    virtual void OnLoginFailed(int code, int arg1, int arg2);
    bool RemoveCurrentAccountProfile();
    unsigned char LoadProfile(void* root, void* name, unsigned char useDefault);
private:
    char pad0[0x6C3C - 4];
    int unk6C3C;
    char pad1[0x6C6C - 0x6C40];
    int unk6C6C;
    char pad2[0x6F10 - 0x6C70];
    Gff4::File* file6F10;
};

// FUNCTION: 0x00480FB0
void OnlineFeatures::OnLoginFailed(int code, int arg1, int arg2)
{
    if (g_clientExoApp != 0) {
        GUI::GUISystem* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            GUI::GUILogin* login = sys->GetLoginScreen(0x27);
            if (login != 0) {
                login->ShowErrorResult(code, arg1, arg2);
            }
        }
    }
    if (unk6C6C != 0) {
        RemoveCurrentAccountProfile();
        int ref[3];
        file6F10->GetRootRef(ref);
        if (ref[0] != 0) {
            LoadProfile(ref, &unk6C3C, 1);
        }
    }
}
