struct SoundManager {
    bool PlayWeaponHitSound(int soundMatType, int surfaceMaterial, void* position);
    static SoundManager* Get();
};

struct CRules {
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

struct CProjectile {
    char pad0[0x4a4];
    int projectileRow;

    void PlaySurfaceHitSound(void* hit);
};

// FUNCTION: 0x007E67F0
void CProjectile::PlaySurfaceHitSound(void* hit)
{
    int soundMatType = 0;
    if (g_rules->GetInt(4, projectileRow, 0x35db27aa, &soundMatType)) {
        if ((((unsigned int*)hit)[9] & 0x1000) == 0) {
            SoundManager::Get()->PlayWeaponHitSound(soundMatType, ((int*)hit)[10], hit);
        }
    }
}
