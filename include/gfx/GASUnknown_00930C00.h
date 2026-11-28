#ifndef INC_GASUNKNOWN_00930C00_H
#define INC_GASUNKNOWN_00930C00_H

#include "GFxAction.h"

// RAII guard for GASEnvironment::pASLogger (ctor 0x00930C00, dtor 0x00930C20).
class GASUnknown_00930C00
{
    GASEnvironment *pEnv;
    GFxActionLogger *pOldLogger;

  public:
    GASUnknown_00930C00(GASEnvironment *penv,
                        GFxActionLogger *plogger); // 0x00930C00
    ~GASUnknown_00930C00();                        // 0x00930C20
};

#endif
