// Candidate for 0x004C4DA0 Multithreading::Task::Task.

class ECMemory {
public:
    static int GetCurrentPoolId();
};

namespace Stub {
int __cdecl ReturnMaxInt();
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

    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    unk4 = 100;
    unk8 = 0;
    unkC = kind;
    unk10 = ECMemory::GetCurrentPoolId();
    unk14 = Stub::ReturnMaxInt();
}
