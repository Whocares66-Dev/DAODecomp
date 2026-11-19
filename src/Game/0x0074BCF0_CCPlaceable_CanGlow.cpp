// Candidate for 0x0074BCF0 CCPlaceable::CanGlow. Check: python tools/daocheck.py <this file>

class CCObject {
public:
    bool CanGlow();
};

class CCPlaceable : public CCObject {
public:
    bool CanGlow();
};

// FUNCTION: 0x0074BCF0
bool CCPlaceable::CanGlow() {
    return CCObject::CanGlow() ? true : false;
}
