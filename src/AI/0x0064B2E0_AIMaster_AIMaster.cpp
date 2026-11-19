namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class Container12 {
public:
    int unk0;
    Container12();
    ~Container12();
};

class EffectsManager {
public:
    int pad[2];
    EffectsManager();
    ~EffectsManager();
    void InitHandlerTables();
};

class CSCommandHandler {
public:
    int pad[0x2e];
    CSCommandHandler();
    virtual ~CSCommandHandler();
    virtual void Initialize();
};

class CSSubActionHandler {
public:
    int pad[0x31];
    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void Initialize();
};

class LevelList {
public:
    LevelList();
    std::vector<void*> items;
    int unk10;
};

class AIMaster {
public:
    AIMaster();
    ~AIMaster();
    LevelList levelLists[5];
    Container12 eventQueue;
    EffectsManager* effectsManager;
    CSCommandHandler* commandHandler;
    CSSubActionHandler* subActionHandler;
    int recordScriptNames;
    std::wstring scriptNames;
};

// FUNCTION: 0x0064B2E0
AIMaster::AIMaster() : recordScriptNames(0)
{
    effectsManager = new EffectsManager();
    effectsManager->InitHandlerTables();
    commandHandler = new CSCommandHandler();
    commandHandler->Initialize();
    subActionHandler = new CSSubActionHandler();
    subActionHandler->Initialize();
}
