// The original translation unit of the object 0x004911E0..0x00491300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

void __cdecl operator delete(void *) throw();

#include "LockerUploadRequest.h"
#include "Fesl/TxnPacket.h"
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

typedef char StdOffset0_isPublic[offsetof(StdLayoutClass0, isPublic) == 0x65 ? 1 : -1];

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
    isPublic = other.isPublic;
    silent = other.silent;
}

// From
// src/Online/0x00491280_LockerDownloadRequest_LockerDownloadRequest_constLockerDownloadRequest.cpp
// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest &other)
    : state(other.state), first(other.first), second(other.second)
{
    resourceType = other.resourceType;
    category = other.category;
    flag44 = other.flag44;
}
