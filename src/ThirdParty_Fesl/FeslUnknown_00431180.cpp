// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00431180.h"

// Emit the deleting destructor for the account-service interface vftable.
// FUNCTION: 0x00431180 Fesl::FeslUnknown_00431180::`scalar deleting destructor'
void EmitAccountServiceDestructor(Fesl::FeslUnknown_00431180 *service)
{
    service->FeslUnknown_00431180::~FeslUnknown_00431180();
}
