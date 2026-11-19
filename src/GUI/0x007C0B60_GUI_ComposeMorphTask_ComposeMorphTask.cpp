namespace Multithreading {

class Event {
public:
    void* handle;
    char pad4[0x0C];
    ~Event();
};

class SynchSafePointer {
public:
    int pad0[4];
    void Release();
    ~SynchSafePointer() { Release(); }
};

class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};

}

namespace GUI {

class HeadPreset {
public:
    int pad0[0x18];
    ~HeadPreset();
};

class __declspec(novtable) ComposeMorphTask : public Multithreading::Task {
public:
    int pad4[(0x1c - 4) / 4];
    HeadPreset headPreset;
    Multithreading::SynchSafePointer sync;
    Multithreading::Event event;
    ~ComposeMorphTask();
};

// FUNCTION: 0x007C0B60
ComposeMorphTask::~ComposeMorphTask() {
}

}
