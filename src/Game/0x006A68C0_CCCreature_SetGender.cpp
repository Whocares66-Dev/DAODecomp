// Candidate for 0x006A68C0 CCCreature::SetGender.
#include "CCParty.h"
#include "CCCreature.h"
#include "CTlkTable.h"  // verified class header (tools/adopt.py)
#include "CAppearance.h"

extern CTlkTable* g_tlkTable;
extern bool DAT_00AF1111;
extern bool DAT_00AF1110;

// FUNCTION: 0x006A68C0
void CCCreature::SetGender(int gender)
{
    appearance->SetGender((unsigned char)gender);
    unsigned int a = GetParty()->leader.Get();
    unsigned int b = CGameObject_data.Get();
    if (a != b)
        return;
    if (appearance->gender == 2) {
        g_tlkTable->SetGender(DAT_00AF1111);
        return;
    }
    g_tlkTable->SetGender(DAT_00AF1110);
}