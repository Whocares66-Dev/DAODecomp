// Candidate for 0x00A33E90 CNetLayer::SetMaxPlayers.

#include <CNetLayer.h>

// FUNCTION: 0x00A33E90
void CNetLayer::SetMaxPlayers(unsigned int maxPlayers)
{
    if (maxPlayers >= 4)
        maxPlayers = 4;
    this->maxPlayers = maxPlayers;
}
