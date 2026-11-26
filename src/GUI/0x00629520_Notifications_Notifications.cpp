#include "Notifications.h"

// FUNCTION: 0x00629520
Notifications::Notifications()
    : vec58(0), alerts(ECBase::ECDynArray<Alert*>(0)), uberAlerts(ECBase::ECDynArray<Alert*>(0)), pool(0xd)
{
}
