class CScriptEvent {
public:
    CScriptEvent(const CScriptEvent& other);
    int pad[0x50 / 4];
};

class CScriptLocation {
public:
    CScriptLocation(const CScriptLocation& other) throw();
    int pad[0x30 / 4];
};

class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    int pad[0x7c / 4];
};

class Command {
public:
    Command* CopyFrom(const Command* source);
};

class CommandPool {
public:
    void* AllocateCommand();
};

class CSCommandHandler {
public:
    char pad0[4];
    CommandPool pool;
};

class CAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int index, int arg);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    int selfValid;
    unsigned int selfId;
    void** commandTable;
    void* CopyGameDefinedStructure(int structureType, void* source);
};

// FUNCTION: 0x00674AF0
void* CVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void* source)
{
    if (structureType == 0) {
        if (source != 0) {
            return new CScriptEvent(*(CScriptEvent*)source);
        }
    }
    else if (structureType == 1) {
        if (source != 0) {
            return new CScriptLocation(*(CScriptLocation*)source);
        }
    }
    else if (structureType == 2) {
        if (source != 0) {
            CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0) {
                Command* c = (Command*)h->pool.AllocateCommand();
                c->CopyFrom((const Command*)source);
                return c;
            }
        }
    }
    else {
        if (structureType != 3 && structureType != 4) {
            return (void*)((structureType != 5) - 1 & (unsigned)source);
        }
        if (source != 0) {
            return new CGameEffect(*(CGameEffect*)source);
        }
    }
    return 0;
}
