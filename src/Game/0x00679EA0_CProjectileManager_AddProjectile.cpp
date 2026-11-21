namespace SmartData {
template<class T>
class Attribute {
public:
    int unk0[4];
    T Get();
};
}

namespace std {
template<class T> class list {
public:
    int unk0, unk4, unk8, unkC;
    __declspec(noalias) void push_back(const T& value);
};
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    __declspec(noalias) void push_back(const T& value);
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk04[5];
};
unsigned int GetCurrentThreadId();
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class CProjectile;
class CCArea;

class ProjectileLoadTask : public Multithreading::Task {
public:
    ProjectileLoadTask(CProjectile* projectile, CCArea* area);
    virtual int Execute(float arg);
    CProjectile* projectile;
    CCArea* area;
};

class TwoDimArrayCache {
public:
    void* AddReference(unsigned int key);
};
extern TwoDimArrayCache g_projectileCache;

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_graphicsThreadId;

class CCObject {
public:
    virtual ~CCObject();
    SmartData::Attribute<unsigned int> objectId;
    int pad14[(0x440 - 0x14) / 4];
};

class CProjectile : public CCObject {
public:
    int pad440[(0x4a4 - 0x440) / 4];
    unsigned int projectileRow;
    void LoadModel();
};

template<class T> struct FixedArray {
    T* data;
    unsigned int count;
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
    std::list<unsigned int> active;
    std::vector<unsigned int> loading;
    void StartProjectile(CProjectile* projectile, CCArea* area);
    void AddProjectile(CProjectile* projectile, CCArea* area);
};

// FUNCTION: 0x00679EA0
void CProjectileManager::AddProjectile(CProjectile* projectile, CCArea* area)
{
    if (projectile != 0) {
        unsigned int id = projectile->objectId.Get();
        active.push_back(id);
        const unsigned char synchronousMode = g_clientExoApp->GetGameMode() == 9;
        if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && synchronousMode == 0) {
            id = projectile->objectId.Get();
            loading.push_back(id);
            g_projectileCache.AddReference(projectile->projectileRow);
            ProjectileLoadTask* task = new ProjectileLoadTask(projectile, area);
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        }
        else {
            projectile->LoadModel();
            StartProjectile(projectile, area);
        }
    }
}
