#pragma once

#include "lgLcdConfigureContext.h"
#include "lgLcdNotificationContext.h"

struct lgLcdConnectContextExW {
    LPCWSTR appFriendlyName;
    BOOL isPersistent;
    BOOL isAutostartable;
    lgLcdConfigureContext onConfigure;
    int connection;
    DWORD dwAppletCapabilitiesSupported;
    DWORD dwReserved1;
    lgLcdNotificationContext onNotify;
};
