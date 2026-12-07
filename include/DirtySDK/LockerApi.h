#pragma once
// DirtySDK LockerApi: the online file locker client (directory, download,
// upload). All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

namespace DirtySDK
{

struct LockerApiRef;

void __cdecl LockerApiUpdate(LockerApiRef *ref);        // 0x00A1D5F0
void *__cdecl LockerApiGetDirectory(LockerApiRef *ref); // 0x00A1D9B0
void __cdecl LockerApiSortDirectory(LockerApiRef *ref, int key,
                                    int order);                 // 0x00A1D9D0
void __cdecl LockerApiStartDownload(LockerApiRef *ref, int id); // 0x00A1DA40
int __cdecl LockerApiRead(LockerApiRef *ref, void *buffer);     // 0x00A1DBD0
void __cdecl LockerApiStartUpload(LockerApiRef *ref, const void *entry, int persona, int overwrite,
                                  int metadata);                 // 0x00A1DC20
int __cdecl LockerApiWrite(LockerApiRef *ref, const void *data); // 0x00A1DD10
void __cdecl LockerApiAbort(LockerApiRef *ref);                  // 0x00A1DEE0
unsigned int __cdecl LockerApiGetError(LockerApiRef *ref);       // 0x00A1DF60

} // namespace DirtySDK

// Free functions defined in LockerApi.cpp, declared here once for all users.
namespace DirtySDK
{
struct LockerApiRef;
} // namespace DirtySDK

namespace DirtySDK
{
void FUN_00A1DD60(LockerApiRef *, int);
} // namespace DirtySDK

namespace DirtySDK
{
void FUN_00A1D850(LockerApiRef *);
} // namespace DirtySDK

namespace DirtySDK
{
int FUN_00A1DF70(LockerApiRef *);
} // namespace DirtySDK

namespace DirtySDK
{
void FUN_00A1D890(LockerApiRef *, const char *, const char *);
} // namespace DirtySDK

namespace DirtySDK
{
void FUN_00A1D8D0(LockerApiRef *, const char *, const char *);
} // namespace DirtySDK

namespace DirtySDK
{
void LockerApiAbort(LockerApiRef *);
} // namespace DirtySDK
