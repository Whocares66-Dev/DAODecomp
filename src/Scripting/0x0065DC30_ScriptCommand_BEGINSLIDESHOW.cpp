#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    unsigned find(unsigned short ch, unsigned pos);
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(unsigned count);
};
}

class GameModeController {
public:
    void SetGameMode(int a, int b, void* dlg);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class GameModeDialogData {
public:
    static void* Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force);
};

class ScriptCommand {
public:
    int BEGINSLIDESHOW(int, int);
};

// FUNCTION: 0x0065DC30
int ScriptCommand::BEGINSLIDESHOW(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    std::wstring name(s);
    name = ((ECBase::ECString*)&name)->Left(name.find(0x2e, 0));
    void* dlg = GameModeDialogData::Create(0xffffffff, 0xffffffff, &name, 1);
    if (dlg != 0)
        g_clientExoApp->gameModeController->SetGameMode(4, 1, dlg);
    return 0;
}
