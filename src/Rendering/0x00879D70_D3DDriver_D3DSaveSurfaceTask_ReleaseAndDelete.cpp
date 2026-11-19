namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
};
}

// COM-style interfaces: Release is slot 2 (+8), __stdcall with this pushed.
struct IDirect3DSurface9 {
    virtual void QueryInterface_();
    virtual void AddRef_();
    virtual unsigned long __stdcall Release();
};

struct IDirect3DTexture9 {
    virtual void QueryInterface_();
    virtual void AddRef_();
    virtual unsigned long __stdcall Release();
};

namespace ECFileAccess {
class ImageTextInfo {
public:
    int pad0[1];
    ~ImageTextInfo();
};
}

namespace ECMemory {
void operator_delete(void* p);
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
    IDirect3DSurface9* surface;
    IDirect3DTexture9* texture;
    ECFileAccess::ImageTextInfo* imageTextInfo;
    D3DSaveSurfaceTask();
    virtual void ReleaseAndDelete();
    virtual ~D3DSaveSurfaceTask();
    virtual int Execute(float unused);
};
}

// FUNCTION: 0x00879D70
void D3DDriver::D3DSaveSurfaceTask::ReleaseAndDelete()
{
    ECFileAccess::ImageTextInfo* info;
    if (surface != 0) {
        surface->Release();
    }
    if (texture != 0) {
        texture->Release();
    }
    info = imageTextInfo;
    if (info != 0) {
        info->~ImageTextInfo();
        ECMemory::operator_delete(info);
        imageTextInfo = 0;
    }
    delete this;
}
