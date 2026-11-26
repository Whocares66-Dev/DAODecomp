#include "GUI/GUIMainMenu.h"
#include "ECBase/ECString.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/MessageObserver.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <string>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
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


// From src/GUI/0x0072DFD0_GUI_GUIMainMenu_GUIMainMenu.cpp
// FUNCTION: 0x0072DFD0
GUI::GUIMainMenu::GUIMainMenu()
    : GUIScene(L"MainMenu", L"MainMenu", 5, 0, 0x20)
{
}

// From src/GUI/0x0072E090_GUI_GUIMainMenu_GUIMainMenu.cpp
// FUNCTION: 0x0072E090
GUI::GUIMainMenu::~GUIMainMenu()
{
}
