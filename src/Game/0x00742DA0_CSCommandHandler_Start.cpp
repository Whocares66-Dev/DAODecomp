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

class CSCommandHandler;
typedef int (__thiscall *CSStartHandler)(CSCommandHandler* self, void* command, void* object);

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
    CSStartHandler* startHandlers;
};

// FUNCTION: 0x00742DA0
int CSCommandHandler::Start(void* object, void* command)
{
    if (command != 0 && object != 0) {
        unsigned int idx = ((unsigned char*)command)[2];
        if (startHandlers[idx] != 0) {
            void** slot = *(void***)((char*)object + 0x2dc);
            if (slot != 0) {
                *slot = command;
            }
            typedef void (__thiscall *VFn)(void* self, unsigned char b);
            VFn f = (VFn)((*(void***)object)[0x3b]);
            f(object, ((unsigned char*)command)[2]);
            return startHandlers[idx](this, command, object);
        }
    }
    return 0;
}
