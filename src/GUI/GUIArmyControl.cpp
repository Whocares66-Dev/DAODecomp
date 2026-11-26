#include "GUI/GUIArmyControl.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include <string>
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
class AttrBase2 {
public:
    virtual ~AttrBase2() {}
};
}

namespace SmartData {
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
}

namespace SmartData {
class AttrB {
public:
    virtual ~AttrB();
};
}


// From src/GUI/0x0072B1C0_GUI_GUIArmyControl_GUIArmyControl.cpp
// FUNCTION: 0x0072B1C0
GUI::GUIArmyControl::GUIArmyControl()
    : GUIScene(L"ArmyControl", L"ArmyControl", 1, 0, 0x0)
{
}

// From src/GUI/0x0072B280_GUI_GUIArmyControl_GUIArmyControl.cpp
// FUNCTION: 0x0072B280
GUI::GUIArmyControl::~GUIArmyControl()
{
}
