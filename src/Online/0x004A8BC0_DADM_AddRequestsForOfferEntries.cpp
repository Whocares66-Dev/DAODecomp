#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A8BC0
void DADM::AddRequestsForOfferEntries()
{
    for (unsigned int i = 0; i < offers.size(); ++i) {
        OfferEntry* e = offers[i];
        if (e != 0)
            AddOfferRequest(&e->first, &e->second, &e->third, &e->fourth, true);
    }
}
