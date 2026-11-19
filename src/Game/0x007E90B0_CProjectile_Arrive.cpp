struct SoundEventInstance {
    void Stop(unsigned char immediate);
};

struct TwoDimArrayCache {
    void* GetEntry(unsigned int key);
};

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};

struct CRules {
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CClientExoApp* g_clientExoApp;
extern TwoDimArrayCache g_projectileCache;
extern CRules* g_rules;

struct CProjectile {
    char pad0[0x448];
    int state;
    char pad1[0x484 - 0x44c];
    void* flyingSound;
    char pad2[0x4a4 - 0x488];
    int projectileRow;
    char pad3[0x4c0 - 0x4a8];
    unsigned int targetId;

    void RaiseImpact(void* hitIds);
    void SetWeaponTrailsActive(bool active);
    int StopAttachedEffect();
    void StickInTarget(void* hitObject);
    void Arrive(void* position);
};

// FUNCTION: 0x007E90B0
void CProjectile::Arrive(void* position)
{
    float zero = 0.0f;
    RaiseImpact(0);
    SetWeaponTrailsActive(false);
    StopAttachedEffect();
    int* hitObject = (int*)g_clientExoApp->GetObjectById(targetId);
    if (hitObject != 0) {
        int row = projectileRow;
        void* entry = g_projectileCache.GetEntry(row);
        if (*(float*)((char*)entry + 0x34) > zero) {
            StickInTarget(hitObject);
        }
        void* local = 0;
        if (g_rules->GetInt(4, projectileRow, 0x35db27aa, (int*)&local)) {
            void (__thiscall* fn)(void*, void*, void*) = (void (__thiscall*)(void*, void*, void*))(*(void***)hitObject)[54];
            fn(hitObject, local, position);
        }
    }
    if (flyingSound != 0) {
        ((SoundEventInstance*)flyingSound)->Stop(0);
    }
    state = 3;
}
