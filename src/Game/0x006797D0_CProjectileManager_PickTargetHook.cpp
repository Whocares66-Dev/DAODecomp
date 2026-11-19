extern "C" int __cdecl rand();

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    static unsigned int s_default;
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
    unsigned int PickTargetHook(int result);
};

__forceinline unsigned int& FixedArrayAt(FixedArray<unsigned int>* a, unsigned int idx)
{
    if (idx >= a->count) {
        return FixedArray<unsigned int>::s_default;
    }
    return a->data[idx];
}

// FUNCTION: 0x006797D0
unsigned int CProjectileManager::PickTargetHook(int result)
{
    FixedArray<unsigned int>* p = &hitHooks;
    if (result == 3) {
        p = &missHooks;
    }
    else if (result == 4) {
        p = &result4Hooks;
    }
    unsigned int count = p->count;
    if (count == 1) {
        return FixedArrayAt(p, 0);
    }
    unsigned int idx = (unsigned int)rand() % count;
    return FixedArrayAt(p, idx);
}
