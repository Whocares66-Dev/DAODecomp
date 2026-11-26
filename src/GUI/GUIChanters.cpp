#include "GUI/GUIChanters.h"
#include "ECBase/ECString.h"
#define HasMember(parameters) HasMember(parameters); static const int hasMemberPureSpecifier
#define GetMemberId(parameters) GetMemberId(parameters); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

namespace SmartData {
class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};
}


// From src/GUI/0x0072DC60_GUI_GUIChanters_GUIChanters.cpp
// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters()
    : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}

// From src/GUI/0x0072DD20_GUI_GUIChanters_GUIChanters.cpp
// FUNCTION: 0x0072DD20
GUI::GUIChanters::~GUIChanters()
{
}
