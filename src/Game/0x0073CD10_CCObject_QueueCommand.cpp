// Candidate for 0x0073CD10 CCObject::QueueCommand.

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

namespace std {
template<class T>
class list {
public:
    int pad[4];
    void push_front(void* v);
    void push_back(void* v);
};
}

class CDataArrays {
public:
    void SetObject(unsigned int index, int value);
    void SetInteger(unsigned int index, int value);
    int GetObject(unsigned int index);
    int GetInteger(unsigned int index);
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int type;
    int value;
    char pad1[0x50 - 0x28];
};

class CCCreatureStats {
public:
    void CheckModalAbilities(char autoCancel, unsigned int ability, char shapechange);
};

class CCommand {
public:
    char pad0[2];
    unsigned char type;
    char pad1;
    CDataArrays* data;
    char pad2[8];
    int m10;
};

class C2DASource {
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
    virtual void GetIntByRowId(unsigned int rowId, unsigned int column, int* out);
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

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
    SmartData::Attribute attr4;
    char pad0[0x2CC - 0x14];
    std::list<CCommand*> commandQueue;
    int QueueCommand(CCommand* arg, int where, int param3);
    void RunEventScript(CScriptEvent*& ev);
    int GetCurrentCommandType();
    void ForScript_ClearAllCommands(char a, char b);
};

// FUNCTION: 0x0073CD10
int CCObject::QueueCommand(CCommand* arg, int where, int param3)
{
    if (arg == 0) {
        return 0;
    }
    CCommand* cmd = arg;
    int m10 = cmd->m10;
    if (m10 != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->type = 0x5e;
        ev->value = attr4.Get();
        ((CDataArrays*)ev)->SetObject(0, attr4.Get());
        ((CDataArrays*)ev)->SetInteger(0, cmd->type);
        RunEventScript(ev);
    }
    unsigned int columnHash = 0xed36668a;
    unsigned int cur = GetCurrentCommandType();
    if (cur == cmd->type) {
        columnHash = 0x7569547a;
    }
    if (param3 == -1) {
        param3 = 0;
        C2DASource* t = g_rules->gdaStore->FindTable(0x5e);
        if (t != 0) {
            t->GetIntByRowId(cmd->type, columnHash, &param3);
        }
    }
    unsigned char shapechange = 0;
    void* p = vf10();
    if (p != 0 && param3 == 3) {
        int obj = cmd->data->GetObject(0);
        void* p2 = vf10();
        shapechange = obj != *(int*)(*(int*)((char*)p2 + 0xc60) + 4);
    }
    switch (param3) {
    case 1:
        ForScript_ClearAllCommands(0, 0);
        break;
    case 2:
        ForScript_ClearAllCommands(1, 0);
        break;
    case 3:
        ForScript_ClearAllCommands(shapechange, 0);
        break;
    }
    if (where == 1) {
        commandQueue.push_front(&arg);
    } else {
        commandQueue.push_back(&arg);
    }
    p = vf10();
    if (p != 0 && cmd->type == 0x19) {
        int v = cmd->data->GetInteger(0);
        p = vf10();
        ((CCCreatureStats*)((SmartData::Attribute*)((char*)p + 0x7c4))->Get())->CheckModalAbilities(0, v, 0);
    }
    return 1;
}
