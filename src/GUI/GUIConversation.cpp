#include "GUI/GUIConversation.h"
#include "ECBase/ECString.h"
#include <string>
#include <vector>
#include <hash_map>
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#define SetFromAttribute(other) SetFromAttribute(other); static const int setFromAttributePureSpecifier
#include "SmartData/IAttribute.h"
#undef SetFromAttribute
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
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


// From src/GUI/0x007336E0_GUI_GUIConversation_GUIConversation.cpp
// FUNCTION: 0x007336E0
GUI::GUIConversation::GUIConversation()
    : GUIScene(L"Conversation", L"conversation", 5, 0, 0)
{
}

// From src/GUI/0x007337A0_GUI_GUIConversation_GUIConversation.cpp
// FUNCTION: 0x007337A0
GUI::GUIConversation::~GUIConversation()
{
}
