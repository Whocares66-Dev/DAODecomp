#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIFloatyLayer {
public:
    void ShowFloatyIcon(void* object, ECBase::ECString* icon);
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
    ECBase::ECString icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return -639;
    void* creature = (void*)g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}
