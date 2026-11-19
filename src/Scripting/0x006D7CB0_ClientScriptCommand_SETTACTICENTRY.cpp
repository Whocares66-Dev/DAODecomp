#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;

class TacticSub {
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
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(int on);
private:
    int unk04[3];
};

class TacticFlag {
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
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(bool on);
private:
    int unk04[3];
};

class PartyTacticEntry {
public:
    char pad0[0x58];
    TacticFlag s58;
    TacticSub s68;
    char pad1[0x10];
    TacticSub s88;
    char pad2[0x10];
    TacticSub sa8;
    TacticSub sb8;
};

class PartyTactics {
public:
    static void* __cdecl EntryOf(int id, int index);
};

class ClientScriptCommand {
public:
    int SETTACTICENTRY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7CB0
int ClientScriptCommand::SETTACTICENTRY(int commandId, int argumentCount)
{
    int idx;
    int obj;
    int b;
    int c;
    int d;
    int e;
    int f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&idx) == 0)
        return -0x27f;
    idx = idx - 1;
    if (g_VirtualMachine->StackPopInteger(&b) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&d) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&e) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&f) == 0)
        return -0x27f;
    PartyTacticEntry* p = (PartyTacticEntry*)PartyTactics::EntryOf(obj, idx);
    if (p != 0) {
        p->s58.SetState(b != 0);

        p->s68.SetState(c);
        p->s88.SetState(d);
        p->sa8.SetState(e);
        p->sb8.SetState(f);
    }
    return 0;
}
