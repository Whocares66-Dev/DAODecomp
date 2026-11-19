#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIFloatyLayer {
public:
    void ShowFloatyIcon(void* object, std::wstring* icon);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class ScriptCommand {
public:
    int SHOWFLOATYICON(int, int);
};

// FUNCTION: 0x00662DB0
int ScriptCommand::SHOWFLOATYICON(int, int)
{
    int object = -1;
    std::wstring icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return -639;
    void* creature = (void*)g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}
