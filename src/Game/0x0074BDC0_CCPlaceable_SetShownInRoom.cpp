// Candidate for 0x0074BDC0 CCPlaceable::SetShownInRoom. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    void ApplyShownInRoomFlag();
};

// keeps its own CCPlaceable: C2352 'CCObject::ApplyShownInRoomFlag' : illegal call of non-static member function
class CCPlaceable : public CCObject {
public:
    int pad0[0x23C / 4];
    unsigned char shownInRoom;
    void SetShownInRoom(bool shown);
};

// FUNCTION: 0x0074BDC0
void CCPlaceable::SetShownInRoom(bool shown)
{
    shownInRoom = shown;
    CCObject::ApplyShownInRoomFlag();
}
