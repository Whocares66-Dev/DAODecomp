template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    static unsigned int s_default;
    void Resize(unsigned int count);
};

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    FixedArray<unsigned int> hitHooks;
    FixedArray<unsigned int> missHooks;
    FixedArray<unsigned int> result4Hooks;
    void InitTargetHookTables();
};

__forceinline unsigned int* FixedSlot(FixedArray<unsigned int>* a, unsigned int idx)
{
    if (idx >= a->count) {
        return &FixedArray<unsigned int>::s_default;
    }
    return a->data + idx;
}

// FUNCTION: 0x00679840
void CProjectileManager::InitTargetHookTables()
{
    hitHooks.Resize(10);
    *FixedSlot(&hitHooks, 0) = 1;
    *FixedSlot(&hitHooks, 1) = 8;
    *FixedSlot(&hitHooks, 2) = 9;
    *FixedSlot(&hitHooks, 3) = 4;
    *FixedSlot(&hitHooks, 4) = 10;
    *FixedSlot(&hitHooks, 5) = 0xe;
    *FixedSlot(&hitHooks, 6) = 0xb;
    *FixedSlot(&hitHooks, 7) = 0xf;
    *FixedSlot(&hitHooks, 8) = 0x12;
    *FixedSlot(&hitHooks, 9) = 0x15;
    missHooks.Resize(1);
    *FixedSlot(&missHooks, 0) = 5;
    result4Hooks.Resize(2);
    *FixedSlot(&result4Hooks, 0) = 5;
    *FixedSlot(&result4Hooks, 1) = 6;
}
