// Candidate for 0x007AAB60 CSSubActionHandler::~CSSubActionHandler.

#include "CombatAnimPicker.h"  // verified class header (tools/adopt.py)
#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "SubActionPool.h"  // verified class header (tools/adopt.py)
void operator delete(void *p);

inline CSubActionController::~CSubActionController() {}

class CSSubActionHandler : public CSubActionController {
public:
    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();

    SubActionPool pool;
    void **handlers;
    void **commandSteps;
    std::vector<void*> progressTypes;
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
