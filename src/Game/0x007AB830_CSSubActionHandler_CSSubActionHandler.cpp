// Candidate for 0x007AB830 CSSubActionHandler::CSSubActionHandler.

class SubActionPool {
public:
    SubActionPool(unsigned int count);
    ~SubActionPool();
    int pad[0x44 / 4];
};

namespace std {
template <class T>
class vector {
public:
    explicit vector(unsigned int count);
    ~vector();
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
    virtual ~CSubActionController();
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

// FUNCTION: 0x007AB830
CSSubActionHandler::CSSubActionHandler()
    : pool(8), progressTypes(0), combatAnimPicker()
{
    handlers = 0;
    commandSteps = 0;
}
