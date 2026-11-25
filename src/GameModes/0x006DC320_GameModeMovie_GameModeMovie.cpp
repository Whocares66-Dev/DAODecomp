// Candidate for 0x006DC320 GameModeMovie::~GameModeMovie.

#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "GameMode.h"
#include "GameModeMovie.h"
#include <string>
#include <vector>
#include "Messages/MessageObserver.h"
// The movie attribute inherits the two default lookup implementations.
// In this header view the signatures are right, but marked pure; keep the
// signatures and attach their zero initializers to constants instead.
#define HasMember(arg) HasMember(arg); static const int hasMemberDefault
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
// Keep Observable itself in Messages; isolate its private container and
// notification-only observer view from the full declarations above.
#include "Messages/Observable.h"

namespace std { template<> vector<wstring>::~vector(); }





// FUNCTION: 0x006DC320
GameModeMovie::~GameModeMovie()
{
}
