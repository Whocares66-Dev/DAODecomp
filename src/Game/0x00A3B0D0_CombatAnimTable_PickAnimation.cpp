// Candidate for 0x00A3B0D0 CombatAnimTable::PickAnimation. Check: python tools/daocheck.py <this file>

class CombatAnimTable {
public:
    unsigned int PickAnimation(void* firstValues, void* secondValues, void* thirdValues, unsigned int attackerId);
    unsigned int PackKeyFromLists(void* firstValues, void* secondValues, void* thirdValues);
    unsigned int PickNonRepeating(unsigned int key, unsigned int attackerId);
};

// FUNCTION: 0x00A3B0D0
unsigned int CombatAnimTable::PickAnimation(void* firstValues, void* secondValues, void* thirdValues, unsigned int attackerId)
{
    return PickNonRepeating(PackKeyFromLists(firstValues, secondValues, thirdValues), attackerId);
}
