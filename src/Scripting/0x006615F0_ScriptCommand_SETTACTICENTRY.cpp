#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class C2DASource {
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
    virtual void GetIntByRowId(int row, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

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
    static bool __cdecl IsCommandValid(int creature, int target, int conditionBase, int command, int param, int item);
};

class ScriptCommand {
public:
    int SETTACTICENTRY(int, int);
};

// FUNCTION: 0x006615F0
int ScriptCommand::SETTACTICENTRY(int, int)
{
    struct { int a0, idx, v08, v0c, v10, a14, a18, a1c, a20, obj, v28; C2DASource* t8d; int v30; } x;
    if (g_pVirtualMachine->StackPopObject(&x.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.idx) == 0)
        return -639;
    x.idx = x.idx - 1;
    if (g_pVirtualMachine->StackPopInteger(&x.v30) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v08) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v0c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v10) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v28) == 0)
        return -639;
    x.a18 = 0;
    x.a1c = 0;
    x.a20 = 0;
    x.a0 = 0;
    x.a14 = 0;
    C2DASource* t89 = g_rules->gdaStore->FindTable(0x89);
    C2DASource* t8b = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* t8c = g_rules->gdaStore->FindTable(0x8c);
    x.t8d = g_rules->gdaStore->FindTable(0x8d);
    if (t89 != 0) {
        t89->GetIntByRowId(x.v0c, 0x2a1af533, &x.a18);
        t89->GetIntByRowId(x.v0c, 0x56bb2ec7, &x.a14);
        if (t8b != 0 && x.a14 >= 0)
            t8b->GetIntByRowId(x.a14, 0x2a1af533, &x.a0);
    }
    if (t8c != 0)
        t8c->GetIntByRowId(x.v08, 0x2a1af533, &x.a1c);
    if (x.t8d != 0)
        x.t8d->GetIntByRowId(x.v10, 0x2a1af533, &x.a20);
    bool ok = PartyTactics::IsCommandValid(x.obj, x.v08, x.a0, x.v10, x.v28, -1);
    if (x.a18 != 0 && x.a1c != 0 && x.a20 != 0 && x.a0 != 0 && ok) {
        PartyTacticEntry* p = (PartyTacticEntry*)PartyTactics::EntryOf(x.obj, x.idx);
        if (p != 0) {
            p->s58.SetState(x.v30 != 0);
            p->s68.SetState(x.v08);
            p->s88.SetState(x.v0c);
            p->sa8.SetState(x.v10);
            p->sb8.SetState(x.v28);
        }
    }
    return 0;
}

