// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"

// FUNCTION: 0x0041E2D0
void ServiceHubImpl::FUN_0041E2D0(Fesl::FeslUnknown_0041D440 *listener)
{
    AddListener(listener);
}
