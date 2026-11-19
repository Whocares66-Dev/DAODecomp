// Candidate for 0x007C68E0 MapObject::SetPlayerLocationByPinId.

class CClientExoApp {
public:
    void* GetMapLocationById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace Core {
template <class T>
struct VectorView {
    bool VectorContains(T* value);
};
}

class LocationsAttr {
public:
    void* GetAddress_0xC();
};

class PlayerLocAttr {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetLocation(void* loc);
};

class MapObject {
public:
    char pad0[0xD0];
    LocationsAttr locations;
    char pad1[0x16C - 0xD0 - sizeof(LocationsAttr)];
    PlayerLocAttr playerLocation;
    unsigned char SetPlayerLocationByPinId(int pinId);
};

// FUNCTION: 0x007C68E0
unsigned char MapObject::SetPlayerLocationByPinId(int pinId)
{
    unsigned char result = 0;
    void* p = g_clientExoApp->GetMapLocationById(pinId);
    void* key = p;
    if (p != 0) {
        if (((Core::VectorView<unsigned int>*)locations.GetAddress_0xC())->VectorContains((unsigned int*)&key)) {
            playerLocation.SetLocation(p);
            result = 1;
        }
    }
    return result;
}
