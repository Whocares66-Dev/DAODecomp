namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline(float timeout);
    int pad0[5];
};
}

namespace GraphicsStructures {

class ObjectParams {
public:
    ObjectParams();
    ~ObjectParams();
    void* operator=(void* source);
    int pad0[35];
};

class ConstructTask : public Multithreading::Task {
public:
    ConstructTask() : Multithreading::Task(5) {
        unk18 = 0;
    }
    int unk18;
};

class ConstructObjectTask : public ConstructTask {
public:
    ConstructObjectTask();
    virtual ~ConstructObjectTask();
    void* unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x00578200
GraphicsStructures::ConstructObjectTask::ConstructObjectTask()
{
}
