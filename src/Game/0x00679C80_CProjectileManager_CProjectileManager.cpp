namespace std {
}
namespace Core {
template<class T> class ListQueue {
public:
    int unk0, unk4, unk8, unkC;
    ListQueue(unsigned int alloc);
    ~ListQueue() throw();
};
}
namespace std {
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    vector(unsigned int alloc);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

template<class T> class FixedArray {
public:
    int unk0, unk4;
    FixedArray(unsigned int count);
    ~FixedArray();
};

class CProjectileManager {
public:
    CProjectileManager();
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    void InitTargetHookTables();
    FixedArray<unsigned int> hitHooks;
    FixedArray<unsigned int> missHooks;
    FixedArray<unsigned int> result4Hooks;
    Core::ListQueue<unsigned int> active;
    std::vector<unsigned int> loading;
};

// FUNCTION: 0x00679C80
CProjectileManager::CProjectileManager()
    : hitHooks(0), missHooks(0), result4Hooks(0), active(0), loading(0)
{
    InitTargetHookTables();
}

