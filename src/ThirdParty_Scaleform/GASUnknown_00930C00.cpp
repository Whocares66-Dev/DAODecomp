// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASUnknown_00930C00.h"

// FUNCTION: 0x00930C00
GASUnknown_00930C00::GASUnknown_00930C00(GASEnvironment *env,
                                         GFxActionLogger *logger)
    : pEnv(env), pOldLogger(env->GetASLogger()) {
  env->SetASLogger(logger);
}

// Restores the saved ActionScript logger on the environment.
// FUNCTION: 0x00930C20
GASUnknown_00930C00::~GASUnknown_00930C00() { pEnv->SetASLogger(pOldLogger); }
