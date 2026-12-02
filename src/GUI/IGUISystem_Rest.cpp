#include "IGUISystem.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)

Messages::ClassInfo IGUISystem::s_classInfo = {-1, 0};

// From src/GUI/0x00402B90_IGUISystem_Clone.cpp
// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}
