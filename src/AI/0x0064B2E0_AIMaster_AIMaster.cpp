#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)
#include "Container12.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

class EffectsManager {
public:
    int pad[2];
    EffectsManager();
    ~EffectsManager();
    void InitHandlerTables();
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

// Preserve the queue's nontrivial exception cleanup and four-byte layout.
class AIMasterEventQueue : public Container12 {
public:
    ~AIMasterEventQueue();
};

class AIMaster {
public:
    AIMaster();
    ~AIMaster();
    LevelList levelLists[5];
    AIMasterEventQueue eventQueue;
    EffectsManager* effectsManager;
    CSCommandHandler* commandHandler;
    CSSubActionHandler* subActionHandler;
    int recordScriptNames;
    ECBase::ECString scriptNames;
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
