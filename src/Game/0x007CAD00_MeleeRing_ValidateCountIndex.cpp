// Candidate for 0x007CAD00 MeleeRing::ValidateCountIndex.

class MeleeRing {
public:
    char pad0[0x18];
    int countIndex;
    void ValidateCountIndex();
};

// FUNCTION: 0x007CAD00
void MeleeRing::ValidateCountIndex()
{
    if (countIndex < 0 || countIndex >= 1)
        countIndex = 0;
}
