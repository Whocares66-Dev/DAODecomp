namespace SmartData {
struct Attribute {
    int Get();
};
}

struct AIMaster {
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

struct CClientExoApp {
    char pad0[0x1ac];
    AIMaster* aiMaster;
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct ProjectileEvent {
    char pad0[0x20];
    int f20;
    int f24;
};

struct CProjectile {
    char pad0[4];
    SmartData::Attribute field4;
    char pad1[0x4b8 - 5];
    bool fromAbility;
    unsigned int casterId;
    char pad2[4];
    unsigned int eventTargetId;
    char pad3[0x4f4 - 0x4c8];
    ProjectileEvent* impactEvent;

    void RaiseImpact(void* hitIds);
    void QueueAbilityCastImpact(void* receiver, void* hitObjects);
    void RaiseAttackImpact(void* object, void* hitIds);
};

// FUNCTION: 0x007E89F0
void CProjectile::RaiseImpact(void* hitIds)
{
    if (eventTargetId == 0xffffffff) {
        eventTargetId = casterId;
    }
    char* object = (char*)g_clientExoApp->GetObjectById(eventTargetId);
    if (object != 0) {
        ProjectileEvent* ev = impactEvent;
        if (ev != 0 && ev->f20 != 0) {
            ev->f24 = field4.Get();
            SmartData::Attribute* a = (SmartData::Attribute*)(object + 4);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, a->Get(), a->Get(), 10, (int)impactEvent);
            impactEvent = 0;
            return;
        }
        if (fromAbility) {
            QueueAbilityCastImpact(object, hitIds);
            return;
        }
        RaiseAttackImpact(object, hitIds);
    }
}
