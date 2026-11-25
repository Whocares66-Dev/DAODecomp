#include "CCObject.h"
#include "CCArea.h"
#include <xmmintrin.h>

// FUNCTION: 0x00695D70
void CCObject::UpdateRoom()
{
    CRoom* room = 0;
    CCArea* area = GetArea();
    if (area != 0) {
        Math::Vector4f off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = GetHeight(0);
        Math::Vector4f p;
        p.v = _mm_add_ps(position.v, off.v);
        room = (CRoom*)area->RoomAt(&p);
    }
    SetRoom(room);
}
