// Candidate for 0x00A33E90 CNetLayer::SetMaxPlayers.

class CNetLayer {
public:
    void SetMaxPlayers(unsigned int maxPlayers);
private:
    char pad0[0x4316c];
public:
    unsigned int maxPlayers;
};

// FUNCTION: 0x00A33E90
void CNetLayer::SetMaxPlayers(unsigned int maxPlayers)
{
    if (maxPlayers >= 4)
        maxPlayers = 4;
    this->maxPlayers = maxPlayers;
}
