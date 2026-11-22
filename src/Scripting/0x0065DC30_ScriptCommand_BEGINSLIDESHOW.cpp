#include <windows.h>
#include "GameModeDialogData.h"  // verified class header (tools/adopt.py)
#define wstring HeaderWideString
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef wstring
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(const wstring&);
    ~wstring();
    unsigned find(wchar_t, unsigned);
    wstring& operator=(const ECBase::ECString&);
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



class ScriptCommand {
public:
    int BEGINSLIDESHOW(int, int);
};

#pragma strict_gs_check(on)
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
