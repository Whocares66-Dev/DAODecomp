#include "GUI/GUIWorldMap.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#define GetTypeTag() INHERITED_SLOT(GetTypeTag, ())
#define SetFromAttribute(other) INHERITED_SLOT(SetFromAttribute, (other))
#define NotifyObservers() INHERITED_SLOT(NotifyObservers, ())
#undef NotifyObservers
#undef SetFromAttribute
#undef GetTypeTag
#undef INHERITED_SLOT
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


// From src/GUI/0x0072ECE0_GUI_GUIWorldMap_GUIWorldMap.cpp
// FUNCTION: 0x0072ECE0
GUI::GUIWorldMap::GUIWorldMap()
    : GUIScene(L"WorldMap", L"WorldMap", 3, 8, 0x10)
{
}

// From src/GUI/0x0072EDA0_GUI_GUIWorldMap_GUIWorldMap.cpp
// FUNCTION: 0x0072EDA0
GUI::GUIWorldMap::~GUIWorldMap() {}
