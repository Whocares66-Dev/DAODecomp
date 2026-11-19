// Candidate for 0x0069B640 CCObject::SetShownInRoom.

class CCObject {
public:
    int pad0[0x23C / 4];
    unsigned char shownInRoom;
    void ApplyShownInRoomFlag();
    void SetShownInRoom(unsigned char on);
};

// FUNCTION: 0x0069B640
void CCObject::SetShownInRoom(unsigned char on)
{
    if (shownInRoom != on) {
        shownInRoom = on;
        ApplyShownInRoomFlag();
    }
}
