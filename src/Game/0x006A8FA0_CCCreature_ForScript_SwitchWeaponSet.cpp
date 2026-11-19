// Candidate for 0x006A8FA0 CCCreature::ForScript_SwitchWeaponSet.

class Equipment {
public:
    int GetActiveWeaponSet();
    int GetSetCount();
    void SwitchToSet(unsigned int index);
};

class CCObject {
public:
    void SetModelRoom();
};

class EquipAttr {
public:
    Equipment** GetAddress_0xC();
    int pad[4];
};

class CCCreature {
public:
    int pad0[0xBE0 / 4];
    EquipAttr equipment;  // 0xBE0

    void ForScript_SwitchWeaponSet(unsigned int index);
};

// FUNCTION: 0x006A8FA0
void CCCreature::ForScript_SwitchWeaponSet(unsigned int index)
{
    Equipment* eq = *equipment.GetAddress_0xC();
    if (index == 0xffffffff)
    {
        index = (unsigned int)(eq->GetActiveWeaponSet() + 1) % (unsigned int)eq->GetSetCount();
    }
    unsigned int total = eq->GetSetCount();
    if (index < total)
    {
        eq->SwitchToSet(index);
        ((CCObject*)this)->SetModelRoom();
    }
}
