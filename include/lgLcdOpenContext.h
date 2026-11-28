#pragma once

#include "lgLcdSoftbuttonsChangedContext.h"

struct lgLcdOpenContext
{
    int connection;
    int index;
    lgLcdSoftbuttonsChangedContext onSoftbuttonsChanged;
    int device;
};
