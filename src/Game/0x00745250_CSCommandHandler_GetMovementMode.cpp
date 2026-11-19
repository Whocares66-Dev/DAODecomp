namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    bool VectorContains(T* value);
    int pad[4];
};
}

class CCCreature {
public:
    bool IsInCombat();
};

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

    CommandPool pool;
    unsigned short nextSequence;
    int endImmediate;
    int endResult;
    void** startHandlers;
    void** endHandlers;
    std::vector<unsigned int> movingCommandTypes;
    CombatAnimTable combatAnimTable;

    int GetMovementMode(void* creature, unsigned int commandType);
};

// FUNCTION: 0x00745250
int CSCommandHandler::GetMovementMode(void* creature, unsigned int commandType)
{
    int mode = 0;
    if (movingCommandTypes.VectorContains(&commandType)) {
        CCCreature* c = (CCCreature*)creature;
        if (c->IsInCombat()) {
            mode = 1;
        } else {
            char flag = *(char*)(*(int*)((char*)c + 0xc60) + 10);
            mode = flag ? 1 : 2;
        }
    }
    return mode;
}
