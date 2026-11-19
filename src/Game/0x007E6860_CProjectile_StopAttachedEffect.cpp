struct VfxManager {
    static VfxManager* Get();
    int Remove(int handle, int flags);
};

struct CProjectile {
    char pad0[0x480];
    int attachedVfxHandle;
    int StopAttachedEffect();
};

// FUNCTION: 0x007E6860
int CProjectile::StopAttachedEffect()
{
    int h = attachedVfxHandle;
    int r = h;
    if (h != -1) {
        r = VfxManager::Get()->Remove(h, 0);
    }
    return r;
}
