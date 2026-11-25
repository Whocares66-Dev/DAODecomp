#include "ScriptCommand.h"
#include <windows.h>

class ExploredAreaMap {
public:
    void SetAllExplored(unsigned char explored);
};

class CClientExoApp {
public:
    void* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00665030
int ScriptCommand::REVEALCURRENTMAP(int, int)
{
    char* area = (char*)g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        ExploredAreaMap* map = *(ExploredAreaMap**)(area + 0x4f8);
        if (map != 0)
            map->SetAllExplored(1);
    }
    return 0;
}
