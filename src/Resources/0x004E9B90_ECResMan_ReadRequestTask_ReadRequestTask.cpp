namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

namespace ECResMan {
class ReadRequestTask : public Multithreading::Task {
public:
    virtual ~ReadRequestTask();
    virtual int Execute(float unused);
    int pad4[6];
    std::wstring name;
};
}

// FUNCTION: 0x004E9B90
ECResMan::ReadRequestTask::~ReadRequestTask()
{
}
