namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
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
    ReadRequestTask();
    virtual ~ReadRequestTask();
    virtual int Execute(float unused);
    int pad4[5];
    int unk18;
    std::wstring name;
    int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    int unk44;
};
}

// FUNCTION: 0x004E9B20
ECResMan::ReadRequestTask::ReadRequestTask() : Multithreading::Task(3)
{
    unk18 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 2;
}
