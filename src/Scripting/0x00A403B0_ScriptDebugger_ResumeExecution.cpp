void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* p);
namespace std {
class wstring {
public:
    int unk00[7];
    wstring(const wstring&);
    ~wstring();
};
}

struct CVirtualMachineScript {
    char pad0[0x218];
    void* code;   // +0x218
    int codeSize;   // +0x21c
    std::wstring name;
    char pad1[4];
};

struct ResumeRecord;

class CVirtualMachine {
public:
    int RunScriptChunk(int* chunk, void* code, int codeSize, ResumeRecord* resume);
    char pad0[0x64];
    int nestingLevel;      // +0x64
    CVirtualMachineScript scripts[10];   // +0x68, stride 0x240
};

class ScriptDebugger;
struct ResumeRecord {
    __forceinline ResumeRecord() : flag(0), mode(0), unk08(0), unk0C(-1), dbg(0) {}
    int flag;
    unsigned int mode;
    int unk08;
    int unk0C;
    ScriptDebugger* dbg;
};

class ScriptDebugger {
public:
    int ResumeExecution(unsigned int mode);
    int SelectFrame(int frame, int mode);
private:
    CVirtualMachine* vm;   // +0
    int* unk04;            // +4
};

// FUNCTION: 0x00A403B0
int ScriptDebugger::ResumeExecution(unsigned int mode)
{
    int flag = (mode != 1);
    const CVirtualMachineScript* f = &vm->scripts[vm->nestingLevel];
    ResumeRecord* r = new ResumeRecord;
    r->flag = flag;
    r->mode = mode;
    r->dbg = this;
    CVirtualMachine* machine = vm;
    int result = machine->RunScriptChunk(unk04, f->code, f->codeSize, r);
    delete r;
    if (result < 0) {
        return 0;
    }
    return SelectFrame(0, 1);
}
