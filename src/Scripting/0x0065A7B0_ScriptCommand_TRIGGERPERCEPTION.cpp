#include <windows.h>

class CRoom;
class CCArea;
class CCCreature;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCObject {
public:
    CCArea* Area();
};

class CCCreature : public CCObject {
public:
    bool IsActivePartyMember();
    int TriggerPerception(unsigned int id, bool active, CCArea* area, CRoom* room, int* pos);
    char pad0[0x120];
    int field120[12];
    int field150;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    CRoom* GetRoomById(int id);
};

class ScriptCommand {
public:
    int TRIGGERPERCEPTION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065A7B0
int ScriptCommand::TRIGGERPERCEPTION(int, int)
{
    unsigned int id1;
    bool active;
    unsigned int id2;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id1);
    int result = 0;
    if (creature != 0) {
        active = creature->IsActivePartyMember();
        CCArea* area = creature->Area();
        if (area != 0) {
            CRoom* room = area->GetRoomById(creature->field150);
            if (room != 0)
                result = creature->TriggerPerception(id2, active, area, room, &creature->field120[0]);
        }
    }
    result = g_pVirtualMachine->StackPushInteger(result);
    return result != 0 ? 0 : -638;
}
