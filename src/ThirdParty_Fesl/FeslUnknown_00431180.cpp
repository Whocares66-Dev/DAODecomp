// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TxnService.h"

// Emit the deleting destructor for the account-service interface vftable.
// FUNCTION: 0x00431180 Fesl::TxnService::`scalar deleting destructor'
void EmitAccountServiceDestructor(Fesl::TxnService *service)
{
    service->TxnService::~TxnService();
}
