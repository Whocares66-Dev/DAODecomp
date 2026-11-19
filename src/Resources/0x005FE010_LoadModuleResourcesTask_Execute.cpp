namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int unk0[7];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int pad0[5];
};
}

class LoadModuleResourcesTask : public Multithreading::Task {
public:
    LoadModuleResourcesTask(const std::wstring& name);
    virtual ~LoadModuleResourcesTask();
    virtual int Execute(float dt);
    std::wstring moduleName;
};

class ModuleResourceManager {
public:
    void LoadModuleResources(std::wstring name, int a, int b, int c);
};

struct ExoApp {
    char pad0[0xc0];
    ModuleResourceManager* resourceManager;
};

extern ExoApp* g_clientExoApp;

// FUNCTION: 0x005FE010
int LoadModuleResourcesTask::Execute(float dt)
{
    ModuleResourceManager* mgr = g_clientExoApp->resourceManager;
    mgr->LoadModuleResources(moduleName, 0, 0, 0);
    delete this;
    return 3;
}
