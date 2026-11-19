namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
    int pad[4];
};
}

class AIMaster {
public:
    void DeliverNow(unsigned int a, unsigned int b, int c, class CScriptEvent* ev);
};

class CScriptEvent {
public:
    CScriptEvent();
    int pad0[8];
    int type;
    int creator;
    unsigned int target;
    int pad1[9];
};

class CCModule {
public:
    int pad0;
    SmartData::Attribute<unsigned int> field_0x4;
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
    void RaisePreTransitionEvent();
};

// FUNCTION: 0x00700830
void WorldMap::RaisePreTransitionEvent()
{
    CCModule* module = g_clientExoApp->GetModule();
    SmartData::Attribute<unsigned int>* attr = &module->field_0x4;
    unsigned int target = attr->Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5c;
    ev->target = target;
    g_clientExoApp->aiMaster->DeliverNow(target, target, 10, ev);
}
