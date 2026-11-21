#include "CCommandController.h"  // verified class header (tools/adopt.py)
#include "CommandPool.h"  // verified class header (tools/adopt.py)
namespace std {

}



class CombatAnimTable {
public:
    CombatAnimTable();
    ~CombatAnimTable();
    int pad[0x14];
};



class CSCommandHandler;
typedef int (__thiscall *CSEndHandler)(CSCommandHandler* self, void* command, void* object);

class CSCommandHandler : public CCommandController {
public:
    CSCommandHandler();
    virtual ~CSCommandHandler();
    virtual void Initialize();
    virtual int Start(void* object, void* command);
    virtual int End(void* object, void* command, int result, int extra);

    CommandPool pool;
    unsigned short nextSequence;
    int endImmediate;
    int endResult;
    void** startHandlers;
    CSEndHandler* endHandlers;
    std::vector<unsigned int> movingCommandTypes;
    CombatAnimTable combatAnimTable;

    CSEndHandler GetEndHandler(unsigned int idx);
};

__forceinline CSEndHandler CSCommandHandler::GetEndHandler(unsigned int idx)
{
    return endHandlers[idx];
}

// FUNCTION: 0x00742190
int CSCommandHandler::End(void* object, void* command, int result, int extra)
{
    unsigned int idx = 0;
    if (command != 0) {
        idx = ((unsigned char*)command)[2];
    }
    endImmediate = extra;
    endResult = result;
    if (endHandlers[idx] != 0) {
        return endHandlers[idx](this, command, object);
    }
    return 0;
}
