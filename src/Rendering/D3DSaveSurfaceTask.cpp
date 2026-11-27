#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "ECFileAccess/FileAccess.h"

extern const DWORD DAT_00AF0448;

extern const DWORD DAT_00AF0458;

namespace ECFileAccess {
class PNGFileAccess : public FileAccess {
public:
  PNGFileAccess(const ECBase::ECString &path, DWORD access, DWORD shareMode,
                int disposition);
  ~PNGFileAccess() {}
  void WriteDescriptionAndEndChunks();
  unsigned int crcTable[0x100];
  unsigned char descriptionWritten;
};
} // namespace ECFileAccess

namespace ECFileAccess {
class JPGFileAccess : public FileAccess {
public:
  JPGFileAccess(const ECBase::ECString &path, DWORD access, DWORD shareMode,
                int disposition);
  ~JPGFileAccess();
  void WriteExifIfAny(ImageTextInfo *info);
  void PostScreenshotToOnlineFeatures(ImageTextInfo *info);
  unsigned char isDragonAgeImage;
  int imageTextStorage[3];
  char pad58[0x38];
  std::wstring name;
};
} // namespace ECFileAccess

enum D3DXIMAGE_FILEFORMAT {
  D3DXIFF_BMP,
  D3DXIFF_JPG,
  D3DXIFF_TGA,
  D3DXIFF_PNG,
  D3DXIFF_DDS
};

extern "C" HRESULT WINAPI D3DXSaveSurfaceToFileW(const wchar_t *name,
                                                 D3DXIMAGE_FILEFORMAT format,
                                                 IDirect3DSurface9 *surface,
                                                 const PALETTEENTRY *palette,
                                                 const RECT *sourceRect);

extern "C" HRESULT WINAPI D3DXSaveTextureToFileW(const wchar_t *name,
                                                 D3DXIMAGE_FILEFORMAT format,
                                                 IDirect3DBaseTexture9 *texture,
                                                 const PALETTEENTRY *palette);

namespace ECMemory {}

// From src/Rendering/0x00879150_D3DDriver_D3DSaveSurfaceTask_Initialize.cpp
// FUNCTION: 0x00879150
void D3DDriver::D3DSaveSurfaceTask::Initialize(const wchar_t *fileName,
                                               int imageFormat,
                                               IDirect3DTexture9 *texture) {
  this->imageFormat = imageFormat;
  this->fileName.Assign(fileName);
  this->surface = 0;
  this->texture = texture;
}

// From
// src/Rendering/0x008794A0_D3DDriver_D3DSaveSurfaceTask_D3DSaveSurfaceTask.cpp
// FUNCTION: 0x008794A0
D3DDriver::D3DSaveSurfaceTask::D3DSaveSurfaceTask()
    : Multithreading::Task(3), imageFormat(0), fileName(), surface(0),
      texture(0), imageTextInfo(0) {}

namespace D3DDriver {
class __declspec(novtable) D3DSaveSurfaceTask;
}

// From
// src/Rendering/0x00879510_D3DDriver_D3DSaveSurfaceTask_D3DSaveSurfaceTask.cpp
// FUNCTION: 0x00879510
D3DDriver::D3DSaveSurfaceTask::~D3DSaveSurfaceTask() {}

// From src/Rendering/0x00879580_D3DDriver_D3DSaveSurfaceTask_Execute.cpp
// FUNCTION: 0x00879580
int D3DDriver::D3DSaveSurfaceTask::Execute(float unused) {
  ECBase::ECString *name;
  D3DXIMAGE_FILEFORMAT fmt;
  switch (this->imageFormat) {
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
  if (surfaceArg) {
    name = &this->fileName;
    D3DXSaveSurfaceToFileW(name->c_str(), fmt, surfaceArg, 0, 0);
  } else {
    name = &this->fileName;
    D3DXSaveTextureToFileW(name->c_str(), fmt, this->texture, 0);
  }
  switch (this->imageFormat) {
  case 3: {
    ECFileAccess::PNGFileAccess png(*name, DAT_00AF0448, DAT_00AF0458, 2);
    if (png.handle != INVALID_HANDLE_VALUE) {
      png.WriteDescriptionAndEndChunks();
    }
    break;
  }
  case 4: {
    ECFileAccess::JPGFileAccess jpg(*name, DAT_00AF0448, DAT_00AF0458, 2);
    if (jpg.handle != INVALID_HANDLE_VALUE) {
      jpg.WriteExifIfAny(this->imageTextInfo);
      jpg.PostScreenshotToOnlineFeatures(this->imageTextInfo);
    }
    break;
  }
  }
  this->ReleaseAndDelete();
  return 3;
}

// From
// src/Rendering/0x00879D70_D3DDriver_D3DSaveSurfaceTask_ReleaseAndDelete.cpp
// FUNCTION: 0x00879D70
void D3DDriver::D3DSaveSurfaceTask::ReleaseAndDelete() {
  ECFileAccess::ImageTextInfo *info;
  if (surface != 0) {
    surface->Release();
  }
  if (texture != 0) {
    texture->Release();
  }
  info = imageTextInfo;
  if (info != 0) {
    info->~ImageTextInfo();
    ::operator delete(info);
    imageTextInfo = 0;
  }
  delete this;
}
