namespace SmartData {
class Attribute {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    unsigned int* GetAddress_0xC();
    void* Get();
    char pad0[0xc];
};
}

class CDataArrays {
public:
    void SetInteger(int index, int value);
    char pad0[0x20];
    int field20;
    void* field24;
    char pad1[0x28];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute field_0x4;
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, CDataArrays* d);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    char pad0[0xa8];
    SmartData::Attribute guiTravelStatus;
    char pad1[0x100 - 0xb8];
    unsigned char transitionBegun;
    bool HandleMessage_WorldMapClosedMessage(int message);
};

// FUNCTION: 0x00700610
bool WorldMap::HandleMessage_WorldMapClosedMessage(int message)
{
    transitionBegun = 0;
    *guiTravelStatus.GetAddress_0xC() = 0;
    guiTravelStatus.Slot9();
    CCModule* mod = g_clientExoApp->GetModule();
    void* pv = mod->field_0x4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->field24 = pv;
    ev->field20 = 0x4b;
    ev->SetInteger(0, *(int*)(message + 4));
    g_clientExoApp->aiMaster->DeliverNow(pv, pv, 10, ev);
    return true;
}
