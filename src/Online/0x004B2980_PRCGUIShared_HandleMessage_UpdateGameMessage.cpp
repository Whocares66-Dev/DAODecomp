namespace Messages {
class Message {
public:
    Message();
    ~Message();
    virtual void GetType();
    virtual void* Clone();
    virtual void InitType();
};
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    virtual void GetType();
    virtual void* Clone();
    virtual void InitType();
};
}

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class PRCGUIShared { public: bool HandleMessage_UpdateGameMessage(void* message); };

// FUNCTION: 0x004B2980
bool PRCGUIShared::HandleMessage_UpdateGameMessage(void* message) {
    if (g_clientExoApp != 0) {
        void* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}

