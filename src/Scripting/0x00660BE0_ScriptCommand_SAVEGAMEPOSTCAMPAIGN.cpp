#include <windows.h>

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    char buf[0x1c];
};
}

class SaveGameMessage {
public:
    SaveGameMessage();
    ~SaveGameMessage();
    int unk0;
    int unk4;
    int unk8;
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CClientExoApp {
public:
    char pad0[0x150];
    void* saveLoadProxy;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SAVEGAMEPOSTCAMPAIGN(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660BE0
int ScriptCommand::SAVEGAMEPOSTCAMPAIGN(int, int)
{
    SaveGameMessage msg;
    ECBase::ECString s;
    msg.unk4 = -1;
    msg.unk8 = 3;
    s.Assign(L"");
    void* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    return 0;
}
