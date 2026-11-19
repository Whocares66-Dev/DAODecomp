struct TwoDimArrayCache {
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_projectileCache;

struct CProjectile {
    char pad0[0x474];
    float arrivedSeconds;
    char pad1[0x4a4 - 0x478];
    int projectileRow;
    int BeginCessation();
    void UpdateImpactTimer(float dt);
};

// FUNCTION: 0x007E6C60
void CProjectile::UpdateImpactTimer(float dt)
{
    arrivedSeconds += dt;
    void* entry = g_projectileCache.GetEntry(projectileRow);
    if (arrivedSeconds >= *(float*)((char*)entry + 0x34)) {
        BeginCessation();
    }
}
