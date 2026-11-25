#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007B08D0 PartyTactics::~PartyTactics.

// PartyTactics inherits concrete implementations of these two slots in this
// build. Keep their header signatures and consume the pure specifiers in
// static constants, which add no instance storage.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These recovered headers carry different declarations of their dependencies.
// Keep each embedded declaration local to the header that requires it.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"

class PartyTacticEntry;

#include "Messages/Private/ObserverArray.h"

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}




template<> void std::vector<ECBase::ECDynArray<PartyTacticEntry*> >::_Tidy() throw();


// FUNCTION: 0x007B08D0
PartyTactics::~PartyTactics()
{
    SetNumTactics(0);
}

