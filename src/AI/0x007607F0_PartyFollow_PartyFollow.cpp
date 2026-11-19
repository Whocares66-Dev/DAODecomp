// Candidate for 0x007607F0 PartyFollow::PartyFollow.

class PartyFollow {
public:
    PartyFollow();
    float GetSlotLength(int slot);
    float slotLength[11];
};

// FUNCTION: 0x007607F0
PartyFollow::PartyFollow()
{
    for (unsigned int slot = 0; slot < 11; ++slot)
        slotLength[slot] = GetSlotLength(slot);
}
