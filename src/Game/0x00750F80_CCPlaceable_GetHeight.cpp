// Candidate for 0x00750F80 CCPlaceable::GetHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x00750F80
float CCPlaceable::GetHeight(int unused) const {
    return height;
}
