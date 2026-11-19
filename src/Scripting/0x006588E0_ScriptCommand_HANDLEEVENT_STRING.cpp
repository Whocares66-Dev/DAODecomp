#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    unsigned Size() const { return *(const unsigned*)(pad + 10); }
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

class CScriptEvent {
public:
    virtual ~CScriptEvent() {}
};

class CCObject;
class CCArea;
class CCModule;

class CGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CCArea* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual CCModule* vf1C();
    int pad[4];
    unsigned char objType;
};

class CCObject {
public:
    int pad[0x26c / 4];
    std::wstring eventScriptName;
    void DeliverEventScript(CScriptEvent** ev, std::wstring* s);
};

class CCArea {
public:
    int pad[0x38c / 4];
    std::wstring eventScriptName;
    void RunEventScript(CScriptEvent* event, void* script);
};

class CCModule {
public:
    int pad[0x1f8 / 4];
    std::wstring eventScriptName;
    void RunEventScript(CScriptEvent* ev, void* script, bool fire);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopString(std::wstring* out);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int HANDLEEVENT_STRING(int, int);
    int unk0;
    int mode;
    int objectId;
};

// FUNCTION: 0x006588E0
int ScriptCommand::HANDLEEVENT_STRING(int, int)
{
    CGameObject* o = 0;
    std::wstring s;
    CScriptEvent* ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    o = (CGameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* obj = (CCObject*)o->vf18();
            if (s.Size() == 0)
                s = obj->eventScriptName;
            obj->DeliverEventScript(&ev, &s);
            ev = 0;
        } else if (o->objType == 4) {
            CCArea* area = o->vf08();
            if (s.Size() == 0)
                s = area->eventScriptName;
            area->RunEventScript(ev, &s);
            ev = 0;
        } else if (o->objType == 3) {
            CCModule* module = o->vf1C();
            if (s.Size() == 0)
                s = module->eventScriptName;
            module->RunEventScript(ev, &s, true);
            ev = 0;
        } else {
            if (ev) {
                delete ev;
                ev = 0;
            }
        }
    } else {
        if (ev) {
            delete ev;
            ev = 0;
        }
    }
    return 0;
}
