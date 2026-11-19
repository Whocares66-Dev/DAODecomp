namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectsManager {
public:
    ~EffectsManager();
};

class CSCommandHandler {
public:
    virtual ~CSCommandHandler();
};

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
};

class PooledList {
public:
    int unk0;
    ~PooledList();
};

class LevelList {
public:
    std::vector<void*> items;
    int unk10;
};

void operator_delete(void* p);

class AIMaster {
public:
    ~AIMaster();
    LevelList levelLists[5];
    PooledList eventQueue;
    EffectsManager* effectsManager;
    CSCommandHandler* commandHandler;
    CSSubActionHandler* subActionHandler;
    int recordScriptNames;
    std::wstring scriptNames;
};

// FUNCTION: 0x0064AF50
AIMaster::~AIMaster()
{
    EffectsManager* em = effectsManager;
    if (em != 0) {
        em->~EffectsManager();
        operator_delete(em);
        effectsManager = 0;
    }
    if (commandHandler != 0) {
        delete commandHandler;
        commandHandler = 0;
    }
    if (subActionHandler != 0) {
        delete subActionHandler;
        subActionHandler = 0;
    }
}
