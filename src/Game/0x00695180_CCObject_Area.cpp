#include "CCObject.h"
#include "CCArea.h"

// FUNCTION: 0x00695180
CCArea* CCObject::Area()
{
    CCArea* area = GetArea();
    if (area != 0) {
        // CGameObject slot 2: the object as an area (CCArea's is the folded return-this 0x0079AF30)
        return (CCArea*)static_cast<CGameObject*>(area)->vf08();
    }
    return 0;
}