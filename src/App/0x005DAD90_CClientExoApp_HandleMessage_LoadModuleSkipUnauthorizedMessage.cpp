// Candidate for 0x005DAD90 CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};

bool Send(void* param_1, void* param_2);
}

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    virtual void GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~DialogBoxClosedMessage();
    virtual void Read();
};
}

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x158 - 0x4];
    void* guiSystem;
    char pad1[0x299 - 0x15C];
    bool field_0x299;
    char pad2[0x29C - 0x29A];
    std::wstring moduleName;

    bool LoadModule(std::wstring name, unsigned int a8);
    bool HandleMessage_LoadModuleSkipUnauthorizedMessage(void* message);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005DAD90
bool CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage(void* message)
{
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, gui);
    }
    if (moduleName.pad[5] != 0) {
        field_0x299 = true;
        LoadModule(moduleName, 0);
    }
    return true;
}
