#include "CodexGroup.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"

struct unk_ptr {};

namespace ECBase {
// Retain the verified storage layout and expose the legacy cleanup entry point.



}




// FUNCTION: 0x006F2FB0
CodexGroup::~CodexGroup()
{
    ((ECBase::ECDynArray<unk_ptr>*)((Stub*)&codexList)->GetAddress_0xC())->DestroyAll(0);
}
