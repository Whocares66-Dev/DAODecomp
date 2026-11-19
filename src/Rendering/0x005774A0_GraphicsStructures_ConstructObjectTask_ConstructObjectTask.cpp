namespace std {
class wstring {
public:
    ~wstring();
    int pad0[4];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
    virtual void RemoveFromQueue();
};
}

namespace GraphicsStructures {

class ObjectParams {
public:
    ObjectParams(const ObjectParams& source);
    ~ObjectParams();
    std::wstring name;
    int pad0[31];
};

class ConstructTask : public Multithreading::Task {
public:
    ConstructTask() : Multithreading::Task(5) { unk18 = 0; }
    int pad0[5];
    int unk18;
};

class ConstructObjectTask : public ConstructTask {
public:
    ConstructObjectTask(void* event, void* params, int word, int pool);
    virtual ~ConstructObjectTask();
    virtual int Execute(float timeout);
    void* unk1C;

    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x005774A0
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void* event, void* params, int word, int pool)
    : ConstructTask(), unk1C(event), unk20(*(const ObjectParams*)params)
{
    unkAC = word;
    unkB0 = pool;
}
