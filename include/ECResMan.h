#pragma once
// Drafted by tools/gen_headers.py for ECResMan: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>
namespace ECBase { class ECString; }

class ECResMan {
public:
    ECBase::ECString GetExtensionForType(int* type);  // 0x004C9E30
    static std::wstring GetFileExtension(std::wstring* path);  // 0x004E6EE0
    static void GpuRimName(void* name);  // 0x004CC230
    static bool IsGpuRimName(void* name);  // 0x004CC2F0
    static unsigned char __stdcall ReloadModelInstances(void* resource);  // 0x00602B70

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char ECResMan_size[sizeof(ECResMan) == 0x1 ? 1 : -1];
