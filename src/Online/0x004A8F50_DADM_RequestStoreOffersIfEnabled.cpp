#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A8F50
void DADM::RequestStoreOffersIfEnabled()
{
    if (unk15b || unk15c) {
        AddRequestsForStoreOffers();
    }
}
