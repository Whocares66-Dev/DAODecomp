namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CVirtualMachine {
public:
    bool RunScriptSituation(void** savedScript, int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCArea {
public:
    int pad0;
    SmartData::Attribute attr;
    void RunAreaEventScript(void* event);
    void EventHandler(int type, int a2, void** p, int a4, int a5);
};

// FUNCTION: 0x0067F180
void CCArea::EventHandler(int type, int a2, void** p, int a4, int a5)
{
    if (type == 1) {
        if (p != 0) {
            g_pVirtualMachine->RunScriptSituation(p, attr.Get(), 1);
        }
    }
    else if (p != 0) {
        RunAreaEventScript(p);
    }
}
