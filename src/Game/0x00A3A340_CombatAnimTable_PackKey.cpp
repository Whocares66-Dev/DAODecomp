// Candidate for 0x00A3A340 CombatAnimTable::PackKey.

class CombatAnimTable {
public:
    char pad0[0x44];
    int thirdBits;      // +0x44
    int unk48;          // +0x48
    int secondBits;     // +0x4C

    unsigned int PackKey(unsigned int first, unsigned int second, unsigned int third);
};

// FUNCTION: 0x00A3A340
unsigned int CombatAnimTable::PackKey(unsigned int first, unsigned int second, unsigned int third)
{
    return first << (secondBits + thirdBits) | second << thirdBits | third;
}
