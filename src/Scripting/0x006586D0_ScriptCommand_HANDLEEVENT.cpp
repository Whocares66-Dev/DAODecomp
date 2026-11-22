#pragma inline_depth(0)
#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace std {
    template<> basic_string<unsigned short>::~basic_string();
}

class CScriptEvent {
public:
    virtual ~CScriptEvent();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopResource(std::basic_string<unsigned short>* out);
};
extern CVirtualMachine* g_pVirtualMachine;

class GameObject {
public:
    virtual int v0();
    virtual int v1();
    virtual GameObject* v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual GameObject* v6();
    virtual GameObject* v7();
    char pad[0x10];
    unsigned char kind;
};

class CCObject : public GameObject {
public:
    void DeliverEventScript(CScriptEvent** ev, std::basic_string<unsigned short>* script);
};

class CCArea : public GameObject {
public:
    void RunEventScript(CScriptEvent* ev, std::basic_string<unsigned short>* script);
};

class CCModule : public GameObject {
public:
    void RunEventScript(CScriptEvent* ev, std::basic_string<unsigned short>* script, bool fire);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int HANDLEEVENT(int, int);
    int unk0;
    int mode;
    int unk8;
};


// FUNCTION: 0x006586D0
int ScriptCommand::HANDLEEVENT(int, int)
{
    std::basic_string<unsigned short> name;
    int zero = 0;
    CScriptEvent* ev;
    ev = (CScriptEvent*)zero;
    if (g_pVirtualMachine->StackPopEngineStructure(zero, (int*)&ev) == zero)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&name) == zero)
        return -639;
    std::basic_string<unsigned short> script(name);
    int pos = script.find(L'.', zero);
    script = (const std::basic_string<unsigned short>&)((ECBase::ECString*)&script)->Left(pos);
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(unk8);

    if (obj != (GameObject*)zero) {
        if (obj->v6() != (GameObject*)zero) {
            CCObject* o = (CCObject*)obj->v6();
            if (*(int*)((char*)&script + 0x14) == zero)
                script = *(std::basic_string<unsigned short>*)((char*)o + 0x26c);
            o->DeliverEventScript(&ev, &script);
            ev = 0;
        } else if (obj->kind == 4) {
            CCArea* a = (CCArea*)obj->v2();
            if (*(int*)((char*)&script + 0x14) == zero)
                script = *(std::basic_string<unsigned short>*)((char*)a + 0x38c);
            a->RunEventScript(ev, &script);
            ev = 0;
        } else if (obj->kind == 3) {
            CCModule* m = (CCModule*)obj->v7();
            if (*(int*)((char*)&script + 0x14) == zero)
                script = *(std::basic_string<unsigned short>*)((char*)m + 0x1f8);
            m->RunEventScript(ev, &script, true);
            ev = 0;
        }
    }
    if (ev) { delete ev; ev = 0; }
    return 0;
}
