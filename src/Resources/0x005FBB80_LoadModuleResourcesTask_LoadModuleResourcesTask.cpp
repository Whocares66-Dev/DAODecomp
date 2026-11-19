namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int pad0[5];
};
}

class __declspec(novtable) LoadModuleResourcesTask : public Multithreading::Task {
public:
    virtual ~LoadModuleResourcesTask();
    std::wstring moduleName;
};

// FUNCTION: 0x005FBB80
LoadModuleResourcesTask::~LoadModuleResourcesTask()
{
}
