class CCObject;
class CScriptEvent;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace std {
class wstring {
public:
    wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetObject(int a, void* b);
    void SetInteger(int a, int b);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class CCObject {
public:
    void QueuePlayerCommand(int a, int b, int c);
    void RunEventScript(CScriptEvent*& ev);
};

class Orders {
public:
    static void OrderReceived(CCObject* param_1, unsigned param_2);
    static void __stdcall Attack(int targetId, void* target);
    static void __stdcall UseObject(int a, int b, unsigned short c);
};

// FUNCTION: 0x007F6550
void __stdcall Orders::UseObject(int a, int b, unsigned short c)
{
    if (b == -1) {
        return;
    }
    if (c == 4) {
        Orders::Attack(a, (void*)b);
        return;
    }
    CCObject* obj = (CCObject*)g_clientExoApp->GetCreatureById(a);
    if (obj == 0) {
        return;
    }
    CDataArrays* arr = new CDataArrays();
    arr->SetObject(0, (void*)b);
    arr->SetInteger(0, c);
    obj->QueuePlayerCommand(0x1f, (int)arr, 0);
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x4e;
    ev->creator = a;
    ev->target = b;
    ev->SetInteger(0, c);
    obj->RunEventScript(ev);
    Orders::OrderReceived(obj, (unsigned)b);
}
