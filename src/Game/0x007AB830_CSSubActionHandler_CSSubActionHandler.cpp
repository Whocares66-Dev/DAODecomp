// Candidate for 0x007AB830 CSSubActionHandler::CSSubActionHandler.

#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "CombatAnimPicker.h"  // verified class header (tools/adopt.py)
#include "SubActionPool.h"  // verified class header (tools/adopt.py)
// The progress types are an ECDynArray<unsigned int> (count constructor 0x007A9950); its out-of-line destructor folds
// with vector::_Tidy (0x0046C760).

#include "CSSubActionHandler.h"


// FUNCTION: 0x007AB830
CSSubActionHandler::CSSubActionHandler()
    : pool(8), progressTypes(0), combatAnimPicker()
{
    handlers = 0;
    commandSteps = 0;
}
