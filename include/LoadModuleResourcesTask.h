#pragma once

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


