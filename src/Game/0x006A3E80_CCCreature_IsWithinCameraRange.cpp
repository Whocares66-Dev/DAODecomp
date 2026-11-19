class CCParty;

class CCObject {
public:
    bool IsWithinCameraRange();
};

class CCCreature : public CCObject {
public:
    int pad0[0xB80 / 4];
    unsigned char seenByParty;
    CCParty* GetParty();
    bool IsWithinCameraRange();
};

// FUNCTION: 0x006A3E80
bool CCCreature::IsWithinCameraRange()
{
    if (!CCObject::IsWithinCameraRange()) {
        return false;
    }
    if (GetParty() == 0) {
        return false;
    }
    if (seenByParty != 0) {
        return true;
    }
    return false;
}
