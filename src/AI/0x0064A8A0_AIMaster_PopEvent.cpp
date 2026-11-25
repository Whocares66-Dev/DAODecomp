// Candidate for 0x0064A8A0 AIMaster::PopEvent. Check: python tools/daocheck.py <this file>

#include "AIEventList.h"


#include "AIMaster.h"


// FUNCTION: 0x0064A8A0
void* AIMaster::PopEvent() {
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    return eventQueue.PopFront();
}
