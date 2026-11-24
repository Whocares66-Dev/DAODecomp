
// keeps its own CCPlaceable: DIFFERS 0x0074bde0 CCPlaceable::SetRoomSeenState  (28 bytes)

// FUNCTION: 0x0074BDE0
#include "CCPlaceable.h"
void CCPlaceable::SetRoomSeenState(int* state)
{
    if (roomSeenState != *state) {
        roomSeenState = *state;
        UpdateGlow();
    }
}
