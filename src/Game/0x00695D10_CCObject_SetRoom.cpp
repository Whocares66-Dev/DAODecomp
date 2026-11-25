// Candidate for 0x00695D10 CCObject::SetRoom.

#include "CCObject.h"
#include "CRoom.h"
#include "AnimBase.h"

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
            // AnimBase.h declares the slot's argument unsigned int; here it is the room
            a->ForwardModel37((unsigned int)r);
        }
        room = r;
        roomId = id;
        UpdateControlledRoom();
    }
}