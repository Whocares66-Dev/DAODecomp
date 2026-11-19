namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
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

class ConstructCrustObjectTask : public GraphicsStructures::ConstructTask {
public:
    int unk1C;
    std::wstring first;
    std::wstring second;
    ConstructCrustObjectTask();
    virtual ~ConstructCrustObjectTask() {}
};
}

// FUNCTION: 0x00572AD0
GraphicsStructures::ConstructCrustObjectTask::ConstructCrustObjectTask()
    : GraphicsStructures::ConstructTask(5)
{
}
