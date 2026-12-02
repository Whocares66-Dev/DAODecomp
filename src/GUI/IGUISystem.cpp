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

// From src/GUI/0x00401DB0_IGUISystem_StaticClassIdPtr.cpp
// FUNCTION: 0x00401DB0
Messages::ClassInfo *IGUISystem::StaticClassIdPtr() throw(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

    // From src/GUI/0x00401E10_IGUISystem_GetClassInfo.cpp
    // FUNCTION: 0x00401E10
    Messages::ClassInfo
    * IGUISystem::GetClassInfo()
{
    return (Messages::ClassInfo *)StaticClassIdPtr();
}

// From src/GUI/0x00401E20_IGUISystem_IGUISystem.cpp
// FUNCTION: 0x00401E20 IGUISystem::~IGUISystem
IGUISystem *MakeIGUISystem()
{
    return new IGUISystem();
}

// From src/GUI/0x00402B90_IGUISystem_Clone.cpp
// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}
