#include <windows.h>
#include <string.h>
struct VersionInfo { DWORD size, major, minor, build, platform; DWORD servicePack[32]; WORD spMajor, spMinor, suite; BYTE product, reserved; };
// Identifies the Windows release using version and system metrics.
// FUNCTION: 0x0041E700
const char* FUN_0041E700() {
    VersionInfo info;
    const char* result = "unknown";
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    if (GetVersionExA((OSVERSIONINFOA*)&info)) {
        if (info.major == 5) {
            if (info.minor != 0) {
                if (info.suite & 0x200) { result = "xp_home"; goto done; }
                if (info.product == 1) { result = "xp_pro"; goto done; }
                if (GetSystemMetrics(0x57)) { result = "xp_media"; goto done; }
            }
        } else if (info.major == 6) result = "vista";
    }
done:
    return result;
}

