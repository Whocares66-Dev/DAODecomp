#include "SmartData/Attribute.h"
#include "CCObject.h"
// Candidate for 0x00697930 CCObject::UpdateControlledRoom.



class CCArea;
class CRoom;

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

#include "CCArea.h"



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
