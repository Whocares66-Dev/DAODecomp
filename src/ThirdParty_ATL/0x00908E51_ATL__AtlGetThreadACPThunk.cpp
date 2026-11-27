#include <windows.h>
namespace ATL {
typedef UINT(WINAPI *ACPFunction)();
extern ACPFunction g_pfnGetConversionACP;
UINT WINAPI FUN_00908E4D();
UINT WINAPI _AtlGetThreadACPFake();
#pragma optimize("y", off)
#pragma optimize("s", on)
// FUNCTION: 0x00908E51
UINT WINAPI _AtlGetThreadACPThunk() {
  OSVERSIONINFOA info;
  info.dwOSVersionInfoSize = sizeof(info);
  GetVersionExA(&info);
  ACPFunction fn =
      info.dwPlatformId == VER_PLATFORM_WIN32_NT && info.dwMajorVersion >= 5
          ? FUN_00908E4D
          : _AtlGetThreadACPFake;
  InterlockedExchange((LONG *)&g_pfnGetConversionACP, (LONG)fn);
  return g_pfnGetConversionACP();
}
} // namespace ATL
