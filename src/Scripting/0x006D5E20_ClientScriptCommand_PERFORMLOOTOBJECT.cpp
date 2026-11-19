#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
    int pad[1];
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
};

class CCParty;

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
    int GetPlaceableById(unsigned int id);
    char pad0[0x114];
    int gameModeController;
};

class CCreature {
public:
    char pad0[0xbf0];
    SmartData::Attribute attr;
};

class CPlaceable {
public:
    char pad0[0x678];
    SmartData::Attribute attr;
};

class ItemMove {
public:
    int pad0[0x18];
    ~ItemMove() throw();
};

class ItemLocation {
public:
    static void MoveAllItems(ItemMove* move, void* dest, void* src);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int PERFORMLOOTOBJECT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5E20
int ClientScriptCommand::PERFORMLOOTOBJECT(int commandId, int argumentCount)
{
    unsigned int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
            id = 0xffffffff;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        int a = g_clientExoApp->GetCreatureById(id);
        int b = g_clientExoApp->GetPlaceableById(obj);
        if (a != 0 && b != 0) {
            CCreature* cr = (CCreature*)a;
            CPlaceable* pl = (CPlaceable*)b;
            int raw[0x18];
            ItemMove* move = (ItemMove*)raw;
            ItemLocation::MoveAllItems(move, pl->attr.Get(), cr->attr.Get());
            move->~ItemMove();
        }
    }
    return 0;
}
