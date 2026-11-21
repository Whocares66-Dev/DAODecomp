// Candidate for 0x006A68C0 CCCreature::SetGender.

#include "CTlkTable.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CAppearance {
public:
    void SetGender(unsigned char gender);
    char pad0[0x50];
    unsigned char gender;  // +0x50
};


extern CTlkTable* g_tlkTable;
extern bool DAT_00AF1111;
extern bool DAT_00AF1110;

class CCParty {
public:
    char pad0[0x1e8];
    SmartData::Attribute leader;  // 0x1e8
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr4;   // 0x04
    char pad1[0x7b0 - 5];
    CAppearance* appearance;      // 0x7b0
    CCParty* GetParty();
    void SetGender(int gender);
};

// FUNCTION: 0x006A68C0
void CCCreature::SetGender(int gender)
{
    appearance->SetGender((unsigned char)gender);
    unsigned int a = ((SmartData::Attribute*)((int)GetParty() + 0x1e8))->Get();
    unsigned int b = attr4.Get();
    if (a != b)
        return;
    if (appearance->gender == 2) {
        g_tlkTable->SetGender(DAT_00AF1111);
        return;
    }
    g_tlkTable->SetGender(DAT_00AF1110);
}
