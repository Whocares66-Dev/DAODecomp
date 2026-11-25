#include "DADM/PacketBuffer.h"

namespace ECResMan {
int* Manager();
}

// FUNCTION: 0x004A5500
void DADM::BeginContentEvent(bool installed)
{
    if (ECResMan::Manager() != 0) {
        int* p = ECResMan::Manager();
        *p = *p + 1;
    }
    if (!installed) {
        unk162 = true;
    }
}
