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
    int pad0[5];
};
}

namespace D3DDriver {
class __declspec(novtable) D3DSaveSurfaceTask : public Multithreading::Task {
public:
    int imageFormat;
    std::wstring fileName;
    int surface;
    int texture;
    int imageTextInfo;
    virtual void ReleaseAndDelete();
    virtual ~D3DSaveSurfaceTask();
};
}

// FUNCTION: 0x00879510
D3DDriver::D3DSaveSurfaceTask::~D3DSaveSurfaceTask()
{
}
