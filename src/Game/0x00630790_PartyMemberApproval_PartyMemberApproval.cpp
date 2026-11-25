#include "PartyMemberApproval.h"

// PartyMemberApproval declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x00630790 PartyMemberApproval::~PartyMemberApproval
void EmitPartyMemberApprovalDestructor(PartyMemberApproval* object)
{
    object->PartyMemberApproval::~PartyMemberApproval();
}
