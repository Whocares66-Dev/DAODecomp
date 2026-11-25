// The recovered headers contain incompatible embedded dependency declarations.
// Scope those variants to their owning headers.
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GameMode.h"
#include "GameModeDead.h"
#include "Messages/MessageReceiver.h"

#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

// These two slots have concrete base implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

#include "Messages/Observable.h"


namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}



// FUNCTION: 0x0076DFE0
GameModeDead::~GameModeDead() {}
