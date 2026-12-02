#ifndef INC_GTIMER_H
#define INC_GTIMER_H

#include "GTypes.h"

class GTimer;

class GTimer
{
  public:
    static UInt64 GSTDCALL GetTicks(); // 0x0041A9D0
    static Double GSTDCALL TicksToSeconds(UInt64 ticks);

    static UInt64 GSTDCALL GetProfileTicks();

    static Double GSTDCALL ProfileTicksToSeconds(UInt64 profileTicks);

#ifdef GFC_OS_PS3
  private:
    static double s_fFreqInv;
    static bool s_bInitialized;
#endif
};

#endif
