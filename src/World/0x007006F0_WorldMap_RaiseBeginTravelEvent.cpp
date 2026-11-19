namespace SmartData {
template<class T, class L, class S, class N> class Attribute {
public:
    int storage[4];
    T Get();
};
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
}

void* operator_new(unsigned int size);

class Stub {
public:
    void* GetAddress_0xC();
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class CDataArrays {
public:
    char pad0[0x20];
    int eventType;
    int unk24;
    void* creator;
    void SetString(int index, void* s);
    void SetInteger(int index, int v);
    void SetObject(int index, void* o);
};

class CScriptEvent : public CDataArrays {
public:
    char tail[0x50 - 0x2c];
    CScriptEvent();
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, CDataArrays* d);
};

class MapLocation {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x70 - 0x14];
    int field70;
    char pad2[0x84 - 0x74];
    int field84;
    char pad3[0x158 - 0x88];
    Stub name158;
    char pad4[0x180 - 0x159];
    Stub name180;
};

class MapObject {
public:
    char pad0[0x70];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field70;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    void* GetMapObjectById(unsigned int id);
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    void RaiseBeginTravelEvent(void* fromLocation, void* toLocation);
};

// FUNCTION: 0x007006F0
void WorldMap::RaiseBeginTravelEvent(void* fromLocation, void* toLocation)
{
    MapLocation* from = (MapLocation*)fromLocation;
    MapLocation* to = (MapLocation*)toLocation;
    CCModule* mod = g_clientExoApp->GetModule();
    void* pv2 = mod->field_0x4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->eventType = 0x5b;
    ev->creator = pv2;
    ev->SetString(0, from->name158.GetAddress_0xC());
    ev->SetString(1, to->name158.GetAddress_0xC());
    ev->SetString(2, to->name180.GetAddress_0xC());
    ev->SetInteger(0, from->field84);
    ev->SetInteger(1, to->field84);
    ev->SetObject(0, from->attr4.Get());
    unsigned int mapId = to->field70;
    MapObject* obj = (MapObject*)g_clientExoApp->GetMapObjectById(mapId);
    if (obj != 0) {
        ev->SetInteger(2, obj->field70.Get());
    }
    CClientExoApp* app = g_clientExoApp;
    app->aiMaster->DeliverNow(pv2, pv2, 10, ev);
}
