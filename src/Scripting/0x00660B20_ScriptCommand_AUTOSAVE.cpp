#include <windows.h>

namespace ECBase {
    class ECString {
    public:
        void Assign(const wchar_t* s);
        char pad[0x1c];
    };
}

class SaveGameMessage {
public:
    SaveGameMessage();
    ~SaveGameMessage();
    int unk0;
    int saveField4;
    int saveField8;
    ECBase::ECString name;
};

class Stub {
public:
    bool GetByte_0xC();
};

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

class CClientOptions {
public:
    char pad[0xc8];
};
extern CClientOptions* g_ClientOptions;

class CClientExoApp {
public:
    char pad[0x150];
    void* saveLoadProxy;
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int AUTOSAVE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660B20
int ScriptCommand::AUTOSAVE(int, int)
{
    Stub* opt = (Stub*)((char*)g_ClientOptions + 0xc8);
    if (opt->GetByte_0xC()) {
        SaveGameMessage msg;
        msg.saveField4 = -1;
        msg.saveField8 = 1;
        msg.name.Assign(L"");
        void* proxy = g_clientExoApp->saveLoadProxy;
        Messages::Send(&msg, proxy);
    }
    return 0;
}
