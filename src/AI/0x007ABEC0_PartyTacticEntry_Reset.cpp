#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "PartyTacticEntry.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)






namespace {
// An expression temporary avoids VC8 treating a named string as a GS buffer.
// Inline the derived constructor so SetValue uses the temporary address rather
// than the base constructor return value, as in the original call sequence.
struct EmptyString : ECBase::ECString {
    __forceinline EmptyString() : ECBase::ECString(L"") {}
};
}

// FUNCTION: 0x007ABEC0
void PartyTacticEntry::Reset()
{
    enabled.Set(true);
    target.Set(0);
    condition.Set(0);
    command.Set(0);
    commandParam.Set(0);
    commandItem.Set(-1);
    itemName.Set(EmptyString());
    itemIcon.Set(EmptyString());
    itemResRef.Assign(L"");
    itemTag.Assign(L"");
}
