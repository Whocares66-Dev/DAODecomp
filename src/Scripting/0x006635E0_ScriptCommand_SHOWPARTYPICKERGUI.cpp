#include <windows.h>

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
void Send(void* a, void* b);
}

class ShowPartyPickerMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
};

class GameModeController {
public:
    char pad0[0x58];
    void** modes;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWPARTYPICKERGUI(int, int);
};

// FUNCTION: 0x006635E0
int ScriptCommand::SHOWPARTYPICKERGUI(int, int)
{
    ShowPartyPickerMessage msg;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    void* v = *gmc->modes;
    Messages::Send(&msg, v);
    return 0;
}
