// Candidate for 0x00A3A510 CombatAnimTable::PickRandomAnimation. Check: python tools/daocheck.py <this file>

class CombatAnimTable {
public:
    unsigned int PickRandomAnimation(void* firstValues, void* secondValues, void* thirdValues);
    unsigned int PackKeyFromLists(void* firstValues, void* secondValues, void* thirdValues);
    unsigned int PickRandomRow(unsigned int key);
};

// FUNCTION: 0x00A3A510
unsigned int CombatAnimTable::PickRandomAnimation(void* firstValues, void* secondValues, void* thirdValues)
{
    unsigned int key = PackKeyFromLists(firstValues, secondValues, thirdValues);
    return PickRandomRow(key);
}
