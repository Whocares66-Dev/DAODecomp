namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CDataArrays {
public:
    int pad0[8];
    int unk20;
    void* unk24;
    char pad1[0x50 - 0x28];
    void SetObject(int index, unsigned int id);
    void SetVector(int index, void* v);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCPlaceable {
public:
    int pad0;
    SmartData::Attribute attr;
    void UnstampTrapPatch();
    void RaiseTrapTriggeredEvent(unsigned int objectId, void* position);
};

// FUNCTION: 0x0074F900
void CCPlaceable::RaiseTrapTriggeredEvent(unsigned int objectId, void* position)
{
    UnstampTrapPatch();
    CDataArrays* ev = new CScriptEvent();
    if (ev) {
        ev->unk20 = 0x10;
        ev->unk24 = attr.Get();
        ev->SetObject(0, objectId);
        ev->SetVector(0, position);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr.Get(), (int)attr.Get(), 10, (int)ev);
    }
}
