class CCObject {
public:
    bool IsWithinCameraRange();
};

namespace World {
float __cdecl DistanceToCamera(void* object);
}

namespace CCArea {
bool __cdecl IsCurrentAreaRoomLevel();
}

class CCParty {
public:
    bool IsObjectInMemberRoom(void* obj);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

// keeps its own CCPlaceable: C2365 'CCArea' : redefinition; previous definition was 'namespace'
class CCPlaceable : public CCObject {
public:
    int pad0[0x10 / 4];
    bool IsWithinCameraRange();
};

// FUNCTION: 0x0074CA20
bool CCPlaceable::IsWithinCameraRange()
{
    static float s_range = 50.0f;
    if (!CCObject::IsWithinCameraRange())
        return false;
    if (World::DistanceToCamera(this) > s_range)
        return false;
    if (CCArea::IsCurrentAreaRoomLevel()) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party == 0)
            return false;
        return party->IsObjectInMemberRoom(this);
    }
    return true;
}
