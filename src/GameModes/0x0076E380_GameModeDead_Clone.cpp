// Candidate for 0x0076E380 GameModeDead::Clone.

// The recovered headers carry different declarations for their dependencies.
// Keep each dependency local to the header that describes its layout.
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GameMode.h"
#include "GameModeDead.h"
#include "Messages/MessageReceiver.h"
// These two slots have inherited implementations at 0x00407230 and
// 0x00406000. Bind the header's trailing "= 0" to layout-neutral constants
// so the declarations retain their signatures and occupy their original slots.
#define HasMember(parameter) HasMember(parameter); static const int hasMemberPureSpecifier
#define GetMemberId(parameter) GetMemberId(parameter); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <vector>

#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"


namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}



// FUNCTION: 0x0076E380
SmartData::SmartObject* GameModeDead::Clone()
{
    return new GameModeDead(*this);
}
