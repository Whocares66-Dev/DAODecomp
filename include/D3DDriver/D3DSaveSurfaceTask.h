#pragma once
#include "ECBase/ECString.h"
#include <windows.h>
#include <d3d9.h>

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


