#pragma once

#include "lgLcdConfigureContext.h"

struct lgLcdConnectContextW
{
    LPCWSTR appFriendlyName;
    BOOL isPersistent;
    BOOL isAutostartable;
    lgLcdConfigureContext onConfigure;
    int connection;
};
