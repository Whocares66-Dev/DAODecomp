// Candidate for 0x007F6A80 MapLocation::RegisterObject.

class Stub {
public:
    void* GetAddress_0xC();
};

class CCModule {
public:
    void SetNamedSlot(int a, int b);
};

class MapLocation;

class CGameObjectArray {
public:
    unsigned int AddObject(void* a, MapLocation* b);
};

class CClientExoApp {
public:
    char pad0[0xCC];
    CGameObjectArray* objects;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Attribute {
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
    virtual void vf54(unsigned int id);
    void* Get();
    char pad[0x24];
};
}

class MapLocation {
public:
    char pad0[4];
    SmartData::Attribute field4;
    char pad1[0x70 - 4 - 0x28];
    unsigned int ownerMapId;
    char pad2[0x130 - 0x74];
    SmartData::Attribute tag;
    void RegisterObject(int ownerMapId);
};

// FUNCTION: 0x007F6A80
void MapLocation::RegisterObject(int ownerMapId)
{
    typedef void (__thiscall *VF)(void*, unsigned int);
    CGameObjectArray* arr = g_clientExoApp->objects;
    void** vt = *(void***)&field4;
    SmartData::Attribute* attr = &field4;
    unsigned int id = arr->AddObject(attr->Get(), this);
    ((VF)vt[21])(attr, id);
    g_clientExoApp->GetModule()->SetNamedSlot((int)((Stub*)&tag)->GetAddress_0xC(), (int)attr->Get());
    this->ownerMapId = ownerMapId;
}
