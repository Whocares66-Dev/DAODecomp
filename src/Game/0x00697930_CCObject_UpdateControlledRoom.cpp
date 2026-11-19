// Candidate for 0x00697930 CCObject::UpdateControlledRoom.

namespace SmartData {
class Attribute {
public:
    int Get();
};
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

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr;
    char pad1[0x41C - 8];
    CRoom* room;
    CCArea* Area();
    void UpdateControlledRoom();
};

// FUNCTION: 0x00697930
void CCObject::UpdateControlledRoom()
{
    int a = attr.Get();
    int id = g_clientExoApp->GetControlledCreatureId();
    if (a == id) {
        CCArea* area = Area();
        if (area != 0) {
            area->SetFocusObject(room);
        }
    }
}
