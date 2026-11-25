// Candidate for 0x00695D10 CCObject::SetRoom.

class CRoom {
public:
    int pad0[5];
    int roomId;
};

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void ForwardModel37(CRoom* room);
};

#include "CCObject.h"

// FUNCTION: 0x00695D10
void CCObject::SetRoom(CRoom* r)
{
    int id = -1;
    if (r != 0) {
        id = r->roomId;
    }
    if (room != r || id != roomId) {
        AnimBase* a = animBase;
        if (a != 0) {
            a->ForwardModel37(r);
        }
        room = r;
        roomId = id;
        UpdateControlledRoom();
    }
}
