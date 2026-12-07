#pragma once

namespace ECBase
{
class ECString;
}
class EclipseGame;

namespace ECResMan
{
class ResMan;

bool __fastcall SetUpSources(EclipseGame *game); // 0x0040DFF0
bool IsValidResourceName(const ECBase::ECString &name,
                         bool strictSingleDot);               // 0x004C55F0
ResMan *Manager();                                            // 0x004C7990
void GpuRimName(ECBase::ECString *name);                      // 0x004CC230
bool IsGpuRimName(const ECBase::ECString *name);              // 0x004CC2F0
ECBase::ECString GetFileExtension(ECBase::ECString *path);    // 0x004E6EE0
unsigned char __stdcall ReloadModelInstances(ECBase::ECString *resource); // 0x00602B70
void ReloadChangedResources(bool flag);                       // 0x006031C0
} // namespace ECResMan

// Free functions defined in ECResMan.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace ECResMan
{
::ECBase::ECString GetFileExtension(::ECBase::ECString *);
} // namespace ECResMan
