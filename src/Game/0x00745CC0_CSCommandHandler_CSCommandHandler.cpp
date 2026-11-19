#include <windows.h>

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class CommandPool {
public:
    CommandPool(unsigned int initialBlocks);
    ~CommandPool();
    void ReleaseAll();
    int pad[0x11];
};

class CombatAnimTable {
public:
    CombatAnimTable();
    ~CombatAnimTable();
    int pad[0x14];
};

class CCommandController {
public:
    virtual ~CCommandController() {}
    virtual void Initialize() = 0;
    virtual int Start(void* object, void* command) = 0;
    virtual int End(void* object, void* command, int result, int extra) = 0;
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
};

// FUNCTION: 0x00745CC0
CSCommandHandler::~CSCommandHandler()
{
    if (startHandlers != 0) {
        operator delete(startHandlers);
        startHandlers = 0;
    }
    if (endHandlers != 0) {
        operator delete(endHandlers);
        endHandlers = 0;
    }
    pool.ReleaseAll();
}
