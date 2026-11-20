#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    unsigned char resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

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
    virtual bool GetIntByRowId(int rowId, unsigned int column, int* value);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class HintPanel {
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
    virtual void SetHint(const LocString& text);
};

class GuiSystem {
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
    virtual void* GetObject(int id);
};

class ClientHud {
public:
    int pad0[0x30];
    HintPanel panel;
};

class CClientExoApp {
public:
    int pad0[0x56];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETEVENTRESOURCE(int, int);
    int SETDEATHHINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660DC0
int ScriptCommand::SETDEATHHINT(int, int argc)
{
    int rowId = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return -639;
    int tableId = 0xcd;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    ClientHud* hud = (ClientHud*)g_clientExoApp->guiSystem->GetObject(0x13);
    if (hud != 0)
    {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0)
        {
            if (table->GetIntByRowId(rowId, 0x406341be, &argc))
            {
                hud->panel.SetHint(LocString(argc));
            }
        }
    }
    return 0;
}
