// Candidate for 0x00A3A440 CombatAnimTable::PackKeyFromLists.

class CombatAnimTable {
public:
    int pad0[0x14 / 4];
    int firstWidths[4];     // +0x14 std::vector<unsigned int> stand-in
    int thirdWidths[4];     // +0x24
    int secondWidths[4];    // +0x34
    int thirdBits;          // +0x44
    int firstBits;          // +0x48
    int secondBits;         // +0x4C

    unsigned int PackBitList(void* values, void* widths, int totalBits);
    unsigned int PackKey(unsigned int first, unsigned int second, unsigned int third);
    unsigned int PackKeyFromLists(void* firstValues, void* secondValues, void* thirdValues);
};

// FUNCTION: 0x00A3A440
unsigned int CombatAnimTable::PackKeyFromLists(void* firstValues, void* secondValues, void* thirdValues)
{
    unsigned int first = PackBitList(firstValues, &firstWidths, firstBits);
    unsigned int second = PackBitList(secondValues, &secondWidths, secondBits);
    unsigned int third = PackBitList(thirdValues, &thirdWidths, thirdBits);
    return PackKey(first, second, third);
}
