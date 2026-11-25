#include "CCObject.h"
// Candidate for 0x00697930 CCObject::UpdateControlledRoom.

namespace SmartData {
}

class CCArea;
class CRoom;

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    void SetFocusObject(void* object);
};


// FUNCTION: 0x00697930
void CCObject::UpdateControlledRoom()
{
    int a = CGameObject_data.Get();
    int id = g_clientExoApp->GetControlledCreatureId();
    if (a == id) {
        CCArea* area = Area();
        if (area != 0) {
            area->SetFocusObject(room);
        }
    }
}
