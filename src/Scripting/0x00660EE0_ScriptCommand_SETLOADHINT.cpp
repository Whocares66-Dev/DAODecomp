#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class LoadHint;

class LocString {
public:
    unsigned char resolved;
    unsigned char pad0;
    unsigned short pad1;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    LocString(unsigned int stringId);
};

class C2DASource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool GetIntByRowId(int row, unsigned int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    char pad0[4];
    GdaStore* gdaStore;
};

extern CRules* g_rules;

namespace GUI {
class GUILoading {
public:
    void ForScript_SetLoadHint(LoadHint* hint);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GuiSystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual GUI::GUILoading* GetScriptBackend(int);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOADHINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660EE0
int ScriptCommand::SETLOADHINT(int, int argc)
{
    int tableId;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    tableId = 0xce;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    GUI::GUILoading* backend = g_clientExoApp->guiSystem->GetScriptBackend(0xe);
    if (backend == 0)
        return 0;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* t = store->FindTable(tableId);
    if (t == 0)
        return 0;
    if (t->GetIntByRowId(a, 0x406341be, &argc)) {
        backend->ForScript_SetLoadHint((LoadHint*)&LocString(argc));
    }
    return 0;
}
