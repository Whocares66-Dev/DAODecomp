#pragma once
// DirtySDK LockerApi: the online file locker client (directory, download,
// upload). All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

#include "DirectoryEntry.h"

namespace DirtySDK
{

struct LockerApiRef;

struct LockerFile
{
    DirectoryEntry info;
    int date;
    int id;
};

struct LockerDirectory
{
    char pers[0x20];
    char game[0x40];
    int numFiles;
    int maxFiles;
    int numBytes;
    int maxBytes;
    LockerFile files[500];
};

typedef void(__cdecl *LockerApiCallback)(LockerApiRef *, int, LockerFile *, void *);

void __cdecl LockerApiUpdate(void *context, unsigned int tick);    // 0x00A1D5F0
LockerDirectory *__cdecl LockerApiGetDirectory(LockerApiRef *ref); // 0x00A1D9B0
void __cdecl LockerApiSortDirectory(LockerApiRef *ref, int key,
                                    int order);                 // 0x00A1D9D0
void __cdecl LockerApiStartDownload(LockerApiRef *ref, int id); // 0x00A1DA40
int __cdecl LockerApiRead(LockerApiRef *ref, void *buffer);     // 0x00A1DBD0
void __cdecl LockerApiStartUpload(LockerApiRef *ref, const DirectoryEntry *entry, const char *persona, int overwrite,
                                  const char *metadata);         // 0x00A1DC20
int __cdecl LockerApiWrite(LockerApiRef *ref, const void *data); // 0x00A1DD10
void __cdecl LockerApiAbort(LockerApiRef *ref);                  // 0x00A1DEE0
unsigned int __cdecl LockerApiGetError(LockerApiRef *ref);       // 0x00A1DF60

LockerApiRef *LockerApiCreate(const char *name, LockerApiCallback callback, void *context); // 0x00A1D750
void LockerApiDeleteFile(LockerApiRef *, int);
void LockerApiDestroy(LockerApiRef *);
int FUN_00A1DF70(LockerApiRef *);
void LockerApiSetCredentials(LockerApiRef *, const char *, const char *);
void LockerApiRequestDirectory(LockerApiRef *, const char *, const char *);
} // namespace DirtySDK
