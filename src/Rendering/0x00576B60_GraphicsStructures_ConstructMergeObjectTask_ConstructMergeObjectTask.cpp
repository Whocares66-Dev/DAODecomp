namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};

template<class T>
class vector {
public:
    ~vector();
private:
    int pad[3];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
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
    std::vector<std::wstring>* unk20;
    std::wstring name;
};
}

// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (unk20 != 0) {
        delete unk20;
        unk20 = 0;
    }
}
