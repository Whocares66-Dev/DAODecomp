#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CRoom {
public:
    char pad[0x100];
    int visibility;
};

class CCArea {
public:
    CRoom* GetRoomById(int roomId);
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CCArea* GetAreaById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D5B50
int ClientScriptCommand::GETROOMVISIBILITY(int commandId, int argumentCount)
{
    int roomId;
    int value = -1;
    if (g_VirtualMachine->StackPopInteger(&roomId) == 0)
        return -0x27f;
    unsigned int creatureId = g_clientExoApp->GetControlledCreatureId();
    CCArea* area = g_clientExoApp->GetAreaById(creatureId);
    if (area != 0) {
        CRoom* room = area->GetRoomById(roomId);
        if (room != 0)
            value = room->visibility;
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
