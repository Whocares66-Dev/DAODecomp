#include "GUI/GUIStartMenu.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#define DAO_ADOPT_STORE_TYPES
#undef DAO_ADOPT_STORE_TYPES
#include "Messages/Observable.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"

namespace SmartData {
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
}

namespace SmartData {
class AttrBase {
public:
    virtual ~AttrBase();
};
}


// From src/GUI/0x0072E6E0_GUI_GUIStartMenu_GUIStartMenu.cpp
// FUNCTION: 0x0072E6E0
GUI::GUIStartMenu::~GUIStartMenu()
{
}

// From src/GUI/0x0072E800_GUI_GUIStartMenu_GUIStartMenu_constGUIStartMenu.cpp
// FUNCTION: 0x0072E800
GUI::GUIStartMenu::GUIStartMenu(const GUIStartMenu& other) : GUIScene(other), data(other.data) {}

// From src/GUI/0x0072E880_GUI_GUIStartMenu_Clone.cpp
// FUNCTION: 0x0072E880
SmartData::SmartObject* GUI::GUIStartMenu::Clone()
{
    return new GUIStartMenu(*this);
}
