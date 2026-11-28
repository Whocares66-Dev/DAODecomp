#pragma once
#include "Multithreading/Task.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include <d3d9.h>

#include "ECFileAccess/ImageTextInfo.h"
namespace ECFileAccess
{
class FileAccess;
}
namespace Multithreading
{
class QueueOwner;
}
namespace D3DDriver
{
class D3DSaveSurfaceTask : public Multithreading::Task
{
  public:
    int imageFormat;
    ECBase::ECString fileName;
    IDirect3DSurface9 *surface;
    IDirect3DTexture9 *texture;
    ECFileAccess::ImageTextInfo *imageTextInfo;
    void Initialize(const wchar_t *fileName, int imageFormat, IDirect3DTexture9 *texture);
    D3DSaveSurfaceTask();
    virtual void ReleaseAndDelete();
    virtual ~D3DSaveSurfaceTask();
    virtual int Execute(float unused);
};
} // namespace D3DDriver
