// Candidate for 0x00572A60 GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[6];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline(float timeout);
private:
    int pad[5];
};
}

namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
    int unk18;
};

class ConstructMergeObjectTask : public GraphicsStructures::ConstructTask {
public:
    ConstructMergeObjectTask();
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
private:
    int pad1C;
    int unk20;
    std::wstring name;
};
}

// FUNCTION: 0x00572A60
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask()
    : GraphicsStructures::ConstructTask(5)
{
    unk20 = 0;
}
