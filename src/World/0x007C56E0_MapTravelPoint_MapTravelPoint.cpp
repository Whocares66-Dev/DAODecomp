#include "MapTravelPoint.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <hash_map>
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"

// This vtable inherits both implementations from IAttribute. Bind the
// header's pure specifiers to constants so the two slots remain concrete.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// These headers each define a different view of the messaging base classes.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"


// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint() {}
