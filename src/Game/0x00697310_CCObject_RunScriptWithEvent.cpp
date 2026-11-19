namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CVirtualMachine {
public:
    void RunScript(void* a, void* b, int c, int d);
};

extern CVirtualMachine* g_pVirtualMachine;

class CScriptEvent {
public:
    int pad0[8];
    int unk20;
};

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr4;
    int pad1[(0x2A8 - 8) / 4];
    CScriptEvent* currentScriptEvent;
    void RunScriptWithEvent(void* scriptEvent, void* script);
};

// FUNCTION: 0x00697310
void CCObject::RunScriptWithEvent(void* scriptEvent, void* script)
{
    CScriptEvent* prev = currentScriptEvent;
    currentScriptEvent = (CScriptEvent*)scriptEvent;
    g_pVirtualMachine->RunScript(script, attr4.Get(), 1, ((CScriptEvent*)scriptEvent)->unk20);
    currentScriptEvent = prev;
}
