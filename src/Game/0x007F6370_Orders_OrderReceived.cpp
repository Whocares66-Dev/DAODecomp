namespace SmartData {
class Attribute {
public:
    unsigned Get();
    int pad[1];
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
};

namespace std {
class wstring {
public:
    wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class CCObject {
public:
    char pad0[4];
    SmartData::Attribute attr;
    void RunEventScript(CScriptEvent*& ev);
};

class Orders {
public:
    static void OrderReceived(CCObject* param_1, unsigned param_2);
};

// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject* param_1, unsigned param_2)
{
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5a;
    ev->creator = param_1->attr.Get();
    ev->target = param_2;
    param_1->RunEventScript(ev);
}
