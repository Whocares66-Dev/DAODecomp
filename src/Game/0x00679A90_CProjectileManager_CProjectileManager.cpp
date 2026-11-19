// Candidate for 0x00679A90 CProjectileManager::~CProjectileManager.

namespace Core {
class PointerArray {
public:
    int unk0;
    int unk4;
    ~PointerArray() throw();
};
}

namespace std {
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<class T> class list {
public:
    int unk0, unk4, unk8, unkC;
    ~list() throw();
};
}

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    Core::PointerArray hitHooks;
    Core::PointerArray missHooks;
    Core::PointerArray result4Hooks;
    std::list<unsigned int> active;
    std::vector<unsigned int> loading;
};

// FUNCTION: 0x00679A90
CProjectileManager::~CProjectileManager()
{
    RemoveAllProjectiles();
}
