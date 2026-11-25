#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
// Candidate for 0x00402B90 IGUISystem::Clone.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)




#include "IGUISystem.h"

// FUNCTION: 0x00402B90
SmartData::SmartObject* IGUISystem::Clone()
{
    return new IGUISystem();
}


