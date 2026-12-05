#include "PCH/GamePCH.h"
#include "PartyMemberApproval.h"
#include "LocString.h"

// FUNCTION: 0x00630580
PartyMemberApproval::PartyMemberApproval() : objectId(0u), approval(0), desc(LocString())
{
    AddNamedMember(L"ObjectID", &objectId);
    AddNamedMember(L"Approval", &approval);
    AddNamedMember(L"Desc", &desc);
}

// FUNCTION: 0x00630790 PartyMemberApproval::~PartyMemberApproval
void EmitPartyMemberApprovalDestructor(PartyMemberApproval *object)
{
    object->PartyMemberApproval::~PartyMemberApproval();
}
