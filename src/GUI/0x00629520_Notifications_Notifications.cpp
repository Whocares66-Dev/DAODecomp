#include "Notifications.h"

// FUNCTION: 0x00629520
Notifications::Notifications()
    : vec58(0), alerts(ECBase::ECDynArray<void*>(0)), uberAlerts(ECBase::ECDynArray<void*>(0)), pool(0xd)
{
}
