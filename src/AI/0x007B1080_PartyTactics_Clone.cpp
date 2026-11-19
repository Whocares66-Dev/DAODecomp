// Candidate for 0x007B1080 PartyTactics::Clone.

class PartyTactics {
public:
    PartyTactics(const PartyTactics& other);
    int pad0[0xf4 / 4];
    void* Clone();
};

// FUNCTION: 0x007B1080
void* PartyTactics::Clone()
{
    return new PartyTactics(*this);
}
