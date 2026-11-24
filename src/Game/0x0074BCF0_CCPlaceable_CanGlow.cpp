// Candidate for 0x0074BCF0 CCPlaceable::CanGlow. Check: python tools/daocheck.py <this file>


// keeps its own CCPlaceable: C2352 'CCObject::CanGlow' : illegal call of non-static member function

// FUNCTION: 0x0074BCF0
#include "CCPlaceable.h"
bool CCPlaceable::CanGlow() {
    return CCObject::CanGlow() ? true : false;
}
