// The original translation unit of the object 0x004911E0..0x00491300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

void __cdecl operator delete(void *) throw();

#include "LockerUploadRequest.h"
#include <stddef.h>

namespace
{
typedef LockerUploadRequest StdLayoutClass0;

typedef char StdOffset0_buffer[offsetof(StdLayoutClass0, buffer) == 0x0 ? 1 : -1];

typedef char StdOffset0_bufferSize[offsetof(StdLayoutClass0, bufferSize) == 0x4 ? 1 : -1];

typedef char StdOffset0_fileName[offsetof(StdLayoutClass0, fileName) == 0x8 ? 1 : -1];

typedef char StdOffset0_directory[offsetof(StdLayoutClass0, directory) == 0x24 ? 1 : -1];

typedef char StdOffset0_description[offsetof(StdLayoutClass0, description) == 0x40 ? 1 : -1];

typedef char StdOffset0_resourceType[offsetof(StdLayoutClass0, resourceType) == 0x5C ? 1 : -1];

typedef char StdOffset0_category[offsetof(StdLayoutClass0, category) == 0x60 ? 1 : -1];

typedef char StdOffset0_overwrite[offsetof(StdLayoutClass0, overwrite) == 0x64 ? 1 : -1];

typedef char StdOffset0_unk65[offsetof(StdLayoutClass0, unk65) == 0x65 ? 1 : -1];

typedef char StdOffset0_silent[offsetof(StdLayoutClass0, silent) == 0x66 ? 1 : -1];

} // namespace

#include "LockerDownloadRequest.h"
#include "LockerManager.h"

// From
// src/Online/0x004911E0_LockerUploadRequest_LockerUploadRequest_constLockerUploadRequest.cpp
// FUNCTION: 0x004911E0
LockerUploadRequest::LockerUploadRequest(const LockerUploadRequest &other)
    : buffer(other.buffer), bufferSize(other.bufferSize), fileName(other.fileName), directory(other.directory),
      description(other.description)
{
    resourceType = other.resourceType;
    category = other.category;
    overwrite = other.overwrite;
    unk65 = other.unk65;
    silent = other.silent;
}

// From
// src/Online/0x00491280_LockerDownloadRequest_LockerDownloadRequest_constLockerDownloadRequest.cpp
// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest &other)
    : state(other.state), first(other.first), second(other.second)
{
    unk3C = other.unk3C;
    unk40 = other.unk40;
    flag44 = other.flag44;
}

// From src/Online/0x004914C0_LockerManager_AcquireLockerUrl.cpp
#include "ECBase/ECString.h"

class OnlineDownload;

class IC;

class IB;

class IA;

#include "Stub.h"

class DownloadResultText
{
  public:
    int unk0;
    char text[256];
    DownloadResultText *FUN_00421E00(OnlineDownload *d);
};

#include "EclipseGame.h"
#include "OnlineFeatures.h"

class OnlineDownload
{
  public:
    char FUN_0041FCE0();
};

class IC
{
  public:
    virtual void vf00();
    virtual void vf04(OnlineDownload *a, OnlineDownload *b, int c);
};

class IB
{
  public:
    virtual IC *vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(OnlineDownload *d);
};

class IA
{
  public:
    virtual void vf00();
    virtual IB *vf04();
};

IA *FUN_0041E250();

extern char DAT_00AEBE94;
