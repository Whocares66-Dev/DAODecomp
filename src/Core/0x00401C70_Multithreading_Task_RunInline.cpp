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

// FUNCTION: 0x00401C70
int Multithreading::Task::RunInline()
{
    return Execute(1000.0f);
}
