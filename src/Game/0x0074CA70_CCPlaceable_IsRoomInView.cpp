// Candidate for 0x0074CA70 CCPlaceable::IsRoomInView. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x0074CA70
bool CCPlaceable::IsRoomInView() const {
    return roomSeenState == 1 ? true : false;
}
