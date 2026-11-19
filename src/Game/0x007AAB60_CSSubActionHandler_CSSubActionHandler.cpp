// Candidate for 0x007AAB60 CSSubActionHandler::~CSSubActionHandler.

void operator delete(void *p);

class SubActionPool {
public:
    SubActionPool(unsigned int count);
    ~SubActionPool();
    void ReleaseAll();
    int pad[0x44 / 4];
};

namespace std {
template <class T>
class vector {
public:
    explicit vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}

class CombatAnimPicker {
public:
    CombatAnimPicker();
    ~CombatAnimPicker();
    int pad[0x68 / 4];
};

class CSubActionController {
public:
    virtual ~CSubActionController() {}
    virtual void Initialize() = 0;
    virtual void Execute() = 0;
};

class CSSubActionHandler : public CSubActionController {
public:
    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();

    SubActionPool pool;
    void **handlers;
    void **commandSteps;
    std::vector<unsigned int> progressTypes;
    CombatAnimPicker combatAnimPicker;
};

// FUNCTION: 0x007AAB60
CSSubActionHandler::~CSSubActionHandler()
{
    if (handlers != 0) {
        operator delete(handlers);
        handlers = 0;
    }
    if (commandSteps != 0) {
        operator delete(commandSteps);
        commandSteps = 0;
    }
    pool.ReleaseAll();
}
