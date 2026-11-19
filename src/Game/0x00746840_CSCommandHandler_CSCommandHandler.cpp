// Stand-in declarations for CSCommandHandler's constructor.

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

class CommandPool {
public:
    CommandPool(unsigned int initialBlocks);
    ~CommandPool();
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
    virtual ~CCommandController();
    virtual void Initialize() = 0;
    virtual int Start(void* object, void* command) = 0;
    virtual int End(void* object, void* command, int result, int extra) = 0;
};

class CSCommandHandler : public CCommandController {
public:
    CSCommandHandler();
    virtual ~CSCommandHandler();
    virtual void Initialize();
    virtual int Start(void* object, void* command);
    virtual int End(void* object, void* command, int result, int extra);

    CommandPool pool;                          // +0x4
    unsigned short nextSequence;               // +0x48
    int endImmediate;                          // +0x4C
    int endResult;                             // +0x50
    void** startHandlers;                      // +0x54
    void** endHandlers;                        // +0x58
    std::vector<unsigned int> movingCommandTypes;  // +0x5C
    CombatAnimTable combatAnimTable;           // +0x6C
};

// FUNCTION: 0x00746840
CSCommandHandler::CSCommandHandler() : pool(0x20), movingCommandTypes(0), combatAnimTable()
{
    nextSequence = 1;
    endImmediate = 0;
}
