#pragma once
struct LockerDirectory;
// DirtySDK LockerApi: the online file locker client (directory, download,
// upload). All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

namespace DirtySDK
{

struct LockerApiRef;

void __cdecl LockerApiUpdate(LockerApiRef *ref);        // 0x00A1D5F0
LockerDirectory *__cdecl LockerApiGetDirectory(LockerApiRef *ref); // 0x00A1D9B0
void __cdecl LockerApiSortDirectory(LockerApiRef *ref, int key,
                                    int order);                 // 0x00A1D9D0
void __cdecl LockerApiStartDownload(LockerApiRef *ref, int id); // 0x00A1DA40
int __cdecl LockerApiRead(LockerApiRef *ref, void *buffer);     // 0x00A1DBD0
void __cdecl LockerApiStartUpload(LockerApiRef *ref, const void *entry, char * persona, int overwrite,
                                  char * metadata);                 // 0x00A1DC20
int __cdecl LockerApiWrite(LockerApiRef *ref, const char *data); // 0x00A1DD10
void __cdecl LockerApiAbort(LockerApiRef *ref);                  // 0x00A1DEE0
unsigned int __cdecl LockerApiGetError(LockerApiRef *ref);       // 0x00A1DF60

} // namespace DirtySDK
