class CVirtualMachine;

class ScriptDebugger
{
public:
    int vm;
    void* programCounter;
    char pad[0xc4 - 8];
    ScriptDebugger();
    ~ScriptDebugger();
    int Poll();
    void EndSession();
    void* ReturnZero();
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

class CVirtualMachine
{
public:
    void RunDebugSession(void* programCounter);
};

// FUNCTION: 0x00A2D9C0
void CVirtualMachine::RunDebugSession(void* programCounter)
{
    ScriptDebugger* dbg = new ScriptDebugger();
    dbg->vm = (int)this;
    dbg->programCounter = programCounter;
    if (dbg->ReturnZero() == (void*)1) {
        while (dbg->Poll() == 1) {
        }
        dbg->EndSession();
    }
    dbg->programCounter = 0;
    dbg->vm = 0;
    delete dbg;
}
