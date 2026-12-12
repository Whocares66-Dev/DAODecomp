#ifndef INC_ASLOGGERHELPER_H
#define INC_ASLOGGERHELPER_H

#include "GFxAction.h"

// RAII guard for GASEnvironment::pASLogger (ctor 0x00930C00, dtor 0x00930C20).
class ASLoggerHelper
{
    GASEnvironment *pEnv;
    GFxActionLogger *pOldLogger;

  public:
    ASLoggerHelper(GASEnvironment *penv,
                   GFxActionLogger *plogger); // 0x00930C00
    ~ASLoggerHelper();                        // 0x00930C20
};

#endif
