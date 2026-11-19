#include <windows.h>

class MarkupSet {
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
    virtual void SetMarkup(int value);
};

class MarkupHost {
public:
    char pad0[0x454];
    MarkupSet markup;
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
    virtual MarkupHost* GetMarkupHost();
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STORESETMARKUP(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065AAD0
int ScriptCommand::STORESETMARKUP(int, int)
{
    unsigned int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    val = 100;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return -639;
    GameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        MarkupHost* h = o->GetMarkupHost();
        if (h != 0)
            h->markup.SetMarkup(val);
    }
    return 0;
}
