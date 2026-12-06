#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "QueuedAbility.h"

// FUNCTION: 0x0062B0C0 ECBase::ECDynArray<QueuedAbility>::Contains
template bool ECBase::ECDynArray<QueuedAbility>::Contains(const QueuedAbility &);

// FUNCTION: 0x0062B140 ECBase::ECDynArray<QueuedAbility>::IndexOf
template int ECBase::ECDynArray<QueuedAbility>::IndexOf(const QueuedAbility &);
