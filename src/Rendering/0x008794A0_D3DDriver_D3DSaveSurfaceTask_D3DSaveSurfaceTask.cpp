namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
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
    int pad0[5];
};
}

namespace D3DDriver {
class D3DSaveSurfaceTask : public Multithreading::Task {
public:
    int imageFormat;
    std::wstring fileName;
    int surface;
    int texture;
    int imageTextInfo;
    D3DSaveSurfaceTask();
    virtual void ReleaseAndDelete();
    virtual ~D3DSaveSurfaceTask();
    virtual int Execute(float unused);
};
}

// FUNCTION: 0x008794A0
D3DDriver::D3DSaveSurfaceTask::D3DSaveSurfaceTask()
    : Multithreading::Task(3), imageFormat(0), fileName(), surface(0), texture(0), imageTextInfo(0)
{
}
