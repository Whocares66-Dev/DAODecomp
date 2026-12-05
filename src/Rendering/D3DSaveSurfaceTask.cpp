// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/JPGFileAccess.h"
#include <d3dx9tex.h>

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

namespace ECMemory
{
}

// The original builds the PNG writer with its destructor inline.
inline ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

// From
// src/Rendering/0x008794A0_D3DDriver_D3DSaveSurfaceTask_D3DSaveSurfaceTask.cpp
// FUNCTION: 0x008794A0
D3DDriver::D3DSaveSurfaceTask::D3DSaveSurfaceTask()
    : Multithreading::Task(3), imageFormat(0), fileName(), surface(0), texture(0), imageTextInfo(0)
{
}

namespace D3DDriver
{
class __declspec(novtable) D3DSaveSurfaceTask;
}

// From
// src/Rendering/0x00879510_D3DDriver_D3DSaveSurfaceTask_D3DSaveSurfaceTask.cpp
// FUNCTION: 0x00879510
D3DDriver::D3DSaveSurfaceTask::~D3DSaveSurfaceTask()
{
}

// From src/Rendering/0x00879580_D3DDriver_D3DSaveSurfaceTask_Execute.cpp
// FUNCTION: 0x00879580
int D3DDriver::D3DSaveSurfaceTask::Execute(float unused)
{
    ECBase::ECString *name;
    D3DXIMAGE_FILEFORMAT fmt;
    switch (this->imageFormat)
    {
    default:
        fmt = D3DXIFF_BMP;
        break;
    case 0:
        fmt = D3DXIFF_BMP;
        break;
    case 1:
        fmt = D3DXIFF_TGA;
        break;
    case 2:
        fmt = D3DXIFF_DDS;
        break;
    case 3:
        fmt = D3DXIFF_PNG;
        break;
    case 4:
        fmt = D3DXIFF_JPG;
        break;
    }
    IDirect3DSurface9 *surfaceArg = this->surface;
    if (surfaceArg)
    {
        name = &this->fileName;
        D3DXSaveSurfaceToFileW(name->c_str(), fmt, surfaceArg, 0, 0);
    }
    else
    {
        name = &this->fileName;
        D3DXSaveTextureToFileW(name->c_str(), fmt, this->texture, 0);
    }
    switch (this->imageFormat)
    {
    case 3: {
        ECFileAccess::PNGFileAccess png(*name, DAT_00AF0448, DAT_00AF0458, 2);
        if (png.handle != INVALID_HANDLE_VALUE)
        {
            png.WriteDescriptionAndEndChunks();
        }
        break;
    }
    case 4: {
        ECFileAccess::JPGFileAccess jpg(name, (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
        if (jpg.handle != INVALID_HANDLE_VALUE)
        {
            jpg.WriteExifIfAny(this->imageTextInfo);
            jpg.PostScreenshotToOnlineFeatures(this->imageTextInfo);
        }
        break;
    }
    }
    this->ReleaseAndDelete();
    return 3;
}
