namespace Multithreading {

class Event {
public:
    void* handle;
    char pad4[0x0C];
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
};

class SynchSafePointer {
public:
    int pad0[2];
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
};

class Task {
public:
    Task(int kind);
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
    int pad0[0x60 / 4];
    HeadPreset();
    ~HeadPreset();
};

class ComposeMorphTask : public Multithreading::Task {
public:
    int pad4[(0x1c - 4) / 4];
    HeadPreset headPreset;
    Multithreading::SynchSafePointer sync;
    int unk84;
    int unk88;
    Multithreading::Event event;
    ComposeMorphTask(void* headPartsSlot, void* partNamesSlot);
    virtual ~ComposeMorphTask();
    virtual int Execute(float unused);
};

// FUNCTION: 0x007C0AC0
ComposeMorphTask::ComposeMorphTask(void* headPartsSlot, void* partNamesSlot)
    : Multithreading::Task(1), sync(0), unk84((int)headPartsSlot), unk88((int)partNamesSlot), event(0, 0)
{
}

}
