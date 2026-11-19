#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCArea {
public:
    void RemoveObjectFromTeam(void* object, int team);
    void AddObjectToTeam(void* object, int team);
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    int pad[0xf0];
    int team;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETTEAMID(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065BC30
int ScriptCommand::SETTEAMID(int, int)
{
    unsigned int id = 0xffffffff;
    int team;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return -639;
    GameObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        CCArea* area = object->GetArea();
        if (area != 0) {
            area->RemoveObjectFromTeam(object, object->team);
            area->AddObjectToTeam(object, team);
            object->team = team;
        }
    }
    return 0;
}
