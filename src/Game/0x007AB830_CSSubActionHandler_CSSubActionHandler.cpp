// Candidate for 0x007AB830 CSSubActionHandler::CSSubActionHandler.

#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "CombatAnimPicker.h"  // verified class header (tools/adopt.py)
#include "SubActionPool.h"  // verified class header (tools/adopt.py)

class CSSubActionHandler : public CSubActionController {
public:
    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();

    SubActionPool pool;
    void **handlers;
    void **commandSteps;
    std::vector<unsigned long> progressTypes;
    CombatAnimPicker combatAnimPicker;
};

// FUNCTION: 0x007AB830
CSSubActionHandler::CSSubActionHandler()
    : pool(8), progressTypes(0), combatAnimPicker()
{
    handlers = 0;
    commandSteps = 0;
}
