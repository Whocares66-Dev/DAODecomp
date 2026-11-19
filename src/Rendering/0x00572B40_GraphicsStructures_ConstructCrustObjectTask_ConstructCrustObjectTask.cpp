namespace std {
class wstring {
public:
    int unk0[7];
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int Execute(float timeout);
};
}

namespace GraphicsStructures {
class __declspec(novtable) ConstructTask : public Multithreading::Task {
public:
};

class __declspec(novtable) ConstructCrustObjectTask : public GraphicsStructures::ConstructTask {
public:
    int unk4[7];
    std::wstring first;
    std::wstring second;
    virtual ~ConstructCrustObjectTask();
    virtual int Execute(float timeout);
};
}

// FUNCTION: 0x00572B40
GraphicsStructures::ConstructCrustObjectTask::~ConstructCrustObjectTask()
{
}
