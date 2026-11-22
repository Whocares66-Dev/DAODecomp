#include "Command.h"
// The header declares only the default constructor. Declare the out-of-line
// copy constructor alongside it for this translation unit.
#define CScriptLocation() CScriptLocation(); CScriptLocation(const CScriptLocation&) throw()
#include "CScriptLocation.h"
#undef CScriptLocation

// The pool header carries private layout declarations for Command and vector.
#define Command PoolCommandLayout
#define vector PoolVectorLayout
#include "CommandPool.h"
#undef vector
#undef Command

// Keep the handler header's embedded pool layout separate from the full API.
namespace HandlerLayout {
#include "CSCommandHandler.h"
}
using HandlerLayout::CSCommandHandler;
class CScriptEvent {
public:
    CScriptEvent(const CScriptEvent& other);
    int pad[0x50 / 4];
};


class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    int pad[0x7c / 4];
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
            return new CScriptLocation(*static_cast<const CScriptLocation*>(source));
        }
    }
    else if (structureType == 2) {
        if (source != 0) {
            CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0) {
                Command* c = (Command*)reinterpret_cast<CommandPool&>(h->pool).AllocateCommand();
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
