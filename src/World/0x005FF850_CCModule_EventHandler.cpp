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

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute attr;
    void RunEventScripts(void* event);
    void EventHandler(int type, int a2, void** p, int a4, int a5);
};

// FUNCTION: 0x005FF850
void CCModule::EventHandler(int type, int a2, void** p, int a4, int a5)
{
    if (type == 1) {
        if (p != 0) {
            g_pVirtualMachine->RunScriptSituation(p, attr.Get(), 1);
        }
    }
    else if (p != 0) {
        RunEventScripts(p);
    }
}
