#include <windows.h>

class Money {
public:
    void Add(int amount);
    void Subtract(int amount);
};

class Stub {
public:
    int pad0[3];
    Money* unkC;
    __declspec(noinline) Money** GetAddress_0xCZq() { return &unkC; }
};

namespace SmartData {
class Attribute {
public:
    int pad0[3];
    int unkC;
    int Get();
};
}

class Inventory {
public:
    int pad[0x28 / 4];
    Stub money;
};

class Notifications {
public:
    void AddMoney(int amount);
};

class CCParty {
public:
    int pad[0x330 / 4];
    Notifications notifications;
    int IsInParty(unsigned int id);
};

class Creature {
public:
    int unk0;
    SmartData::Attribute attr4;
    int pad[(0xbf0 - 0x14) / 4];
    SmartData::Attribute attrBf0;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETGOLD(int, int);
};

// FUNCTION: 0x0066AA00
int ScriptCommand::SETGOLD(int, int)
{
    int amount = 0;
    int flag = 1;
    unsigned int id;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    Creature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        SmartData::Attribute* inv = &c->attrBf0;
        int old = ((SmartData::Attribute*)(((SmartData::Attribute*)(inv->Get() + 0x28))->Get() + 0x90))->Get();
        (*((Inventory*)inv->Get())->money.GetAddress_0xCZq())->Subtract(old);
        (*((Inventory*)inv->Get())->money.GetAddress_0xCZq())->Add(amount);
        if (g_clientExoApp->GetParty()->IsInParty((unsigned int)c->attr4.Get()) != 0 && flag != 0 && amount != old) {
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddMoney(amount - old);
        }
    }
    return 0;
}
