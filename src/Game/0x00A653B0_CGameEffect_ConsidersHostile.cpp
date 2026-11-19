// Candidate for 0x00A653B0 CGameEffect::ConsidersHostile.

class CGameEffect {
public:
    int GetEffectsTableInt(unsigned int columnHash, int defaultValue);
    bool ConsidersHostile();
};

// FUNCTION: 0x00A653B0
bool CGameEffect::ConsidersHostile()
{
    return GetEffectsTableInt(0x1f420294, 0) != 0;
}
