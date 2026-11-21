#pragma once

namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
class Event;
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float timeout) = 0;
    virtual Task* RemoveFromQueue(void*);
    virtual int GetStageCount();
    Task(int kind);
};
}

namespace GraphicsStructures {
class __declspec(novtable) ConstructTask : public Multithreading::Task {
public:
    int unk4[5];
    int unk18;
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
};

class ConstructCrustObjectTask : public ConstructTask {
public:
    Multithreading::Event* unk1C;
    std::wstring first;
    std::wstring second;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    ConstructCrustObjectTask();
    virtual ~ConstructCrustObjectTask();
    virtual int Execute(float timeout);
};
}
