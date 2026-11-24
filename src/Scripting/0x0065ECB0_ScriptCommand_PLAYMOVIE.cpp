#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class GameModeMovie {
public:
    void PlayMovie(std::wstring* name);
};

class GameModeControllerData {
public:
    char pad0[0x28];
    GameModeMovie* movie;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeControllerData* data;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PLAYMOVIE(int, int);
};

// FUNCTION: 0x0065ECB0
int ScriptCommand::PLAYMOVIE(int, int)
{
    std::wstring name;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    GameModeMovie* movie = ctl->data->movie;
    movie->PlayMovie(&std::wstring(name));
    return 0;
}
