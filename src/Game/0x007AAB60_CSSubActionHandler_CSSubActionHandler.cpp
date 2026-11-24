// Candidate for 0x007AAB60 CSSubActionHandler::~CSSubActionHandler.

#include "CombatAnimPicker.h"  // verified class header (tools/adopt.py)
#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "SubActionPool.h"  // verified class header (tools/adopt.py)
// The progress types are an ECDynArray<unsigned int> (count constructor 0x007A9950); its destructor is inline, the
// exe tearing it down with the out-of-line _Tidy (0x0046C760).
template<> void std::vector<unsigned int>::_Tidy() throw();
template<> inline ECBase::ECDynArray<unsigned int>::~ECDynArray() {}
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
    ECBase::ECDynArray<unsigned int> progressTypes;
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
