#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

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

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GETROOMVISIBILITY(int commandId, int argumentCount);
};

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
