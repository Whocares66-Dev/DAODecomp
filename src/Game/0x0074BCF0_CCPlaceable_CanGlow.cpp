// Candidate for 0x0074BCF0 CCPlaceable::CanGlow. Check: python tools/daocheck.py <this file>

class CCObject {
public:
    bool CanGlow();
};

// keeps its own CCPlaceable: C2352 'CCObject::CanGlow' : illegal call of non-static member function
class CCPlaceable : public CCObject {
public:
    bool CanGlow();
};

// FUNCTION: 0x0074BCF0
bool CCPlaceable::CanGlow() {
    return CCObject::CanGlow() ? true : false;
}
