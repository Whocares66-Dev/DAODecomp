#pragma once
#include <windows.h>
#include <d3d9.h>
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned int size;
    unsigned int capacity;
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* s);
};
}
namespace ECFileAccess {
class ImageTextInfo { public: ~ImageTextInfo(); };
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
    int pad[16];
};
}
namespace Multithreading {
class QueueOwner;
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(QueueOwner* owner);
    virtual int GetStageCount();
    int pad0[5];
};
}
namespace D3DDriver {
class D3DSaveSurfaceTask : public Multithreading::Task {
public:
    int imageFormat;
    ECBase::ECString fileName;
    IDirect3DSurface9* surface;
    IDirect3DTexture9* texture;
    ECFileAccess::ImageTextInfo* imageTextInfo;
    void Initialize(const wchar_t* fileName, int imageFormat, IDirect3DTexture9* texture);
    D3DSaveSurfaceTask();
    virtual void ReleaseAndDelete();
    virtual ~D3DSaveSurfaceTask();
    virtual int Execute(float unused);
};
}


