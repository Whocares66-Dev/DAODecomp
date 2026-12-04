// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#define FESL_OUT_OF_LINE_0041CC30
#include "Fesl/FeslUnknown_0041CC30.h"

// FUNCTION: 0x0041CC30 Fesl::ManagerBase::`scalar deleting destructor'

// FUNCTION: 0x0041E4A0
inline Fesl::ManagerBase::~ManagerBase()
{
}

#pragma inline_depth(0)
void EmitManagerBaseDtor(Fesl::ManagerBase *p)
{
    p->ManagerBase::~ManagerBase();
    delete p;
}
#pragma inline_depth()
