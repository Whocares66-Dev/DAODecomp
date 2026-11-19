// Candidate for 0x006A0EA0 CCCreature::SetShownInRoom.

class CCObject {
public:
    int pad0[0x23C / 4];
    unsigned char shownInRoom;
    void SetShownInRoom(unsigned char on);
};

class CCCreature {
public:
    int pad0[0x23C / 4];
    bool shownInRoom;
    int pad1[(0xD00 - 0x240) / 4];
    float timeSinceFullUpdate;
    void SetShownInRoom(bool shown);
};

// FUNCTION: 0x006A0EA0
void CCCreature::SetShownInRoom(bool shown)
{
    if (shown != shownInRoom) {
        ((CCObject*)this)->SetShownInRoom(shown);
        if (shown) {
            timeSinceFullUpdate = -1.0f;
        }
    }
}
