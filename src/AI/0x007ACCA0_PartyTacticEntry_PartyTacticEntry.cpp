#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "PartyTacticEntry.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x007ACCA0 PartyTacticEntry::~PartyTacticEntry.

#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// These two vtable slots have out-of-line IAttribute implementations in the
// game. Consume the header's pure specifiers without changing object layout.
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"






// FUNCTION: 0x007ACCA0
PartyTacticEntry::~PartyTacticEntry()
{
}
