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
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
    virtual void RemoveFromQueue();
};
}

namespace GraphicsStructures {

class ObjectParams {
public:
    ~ObjectParams();
    std::wstring name;
    int pad0[30];
};

class ConstructObjectTask : public Multithreading::Task {
public:
    virtual ~ConstructObjectTask();
    virtual int Execute(float timeout);
    int pad0[6];
    void* unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
{
}
