#include <windows.h>
// Checks whether the Windows major version is at least 6.
// From src/ThirdParty_AMDMultiGPU/0x00A1E260_FUN_00A1E260.cpp
// FUNCTION: 0x00A1E260
int FUN_00A1E260()
{
    OSVERSIONINFOA info;
    int result = 0;
    info.dwOSVersionInfoSize = sizeof(info);
    if (GetVersionExA(&info))
        result = info.dwMajorVersion >= 6;
    return result;
}

// Candidate for 0x00A1E2D0 FUN_00A1E2D0.
// Finds the primary display device (EnumDisplayDevicesA passed in), opens a DC
// on it and calls D3DKMTOpenAdapterFromHdc (passed in); returns the adapter
// handle and VidPn source id. The argument block of that call is the WDK's
// D3DKMT_OPENADAPTERFROMHDC, five dwords: { HDC hDc; UINT hAdapter; LUID
// AdapterLuid (2 dwords); UINT VidPnSourceId; }. The caller (0x00A1E480) is in
// the same original object file, so the compiler gave this function a register
// convention (callback in ecx, one out pointer in ebx).

#include <windows.h>
#include <string.h>

typedef BOOL(WINAPI *EnumDisplayDevicesAFn)(LPCSTR, DWORD, DISPLAY_DEVICEA *, DWORD);
typedef int(WINAPI *OpenAdapterFromHdcFn)(unsigned int *);

// From src/ThirdParty_AMDMultiGPU/0x00A1E2D0_FUN_00A1E2D0.cpp
// FUNCTION: 0x00A1E2D0
static __declspec(noinline) int FUN_00A1E2D0(EnumDisplayDevicesAFn enumDevices, unsigned int *outAdapter,
                                             unsigned int *outSourceId, OpenAdapterFromHdcFn openAdapter)
{
    DISPLAY_DEVICEA dd;
    unsigned int open[5];

    *outAdapter = 0;
    *outSourceId = 0;
    memset(&dd, 0, sizeof(dd));
    dd.cb = sizeof(dd);
    int i = 0;
    BOOL ok = enumDevices(NULL, 0, &dd, 0);
    while (ok && !(dd.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE))
    {
        i++;
        ok = enumDevices(NULL, i, &dd, 0);
    }
    HDC hdc = CreateDCA(NULL, dd.DeviceName, NULL, NULL);
    if (hdc != NULL)
    {
        open[0] = (unsigned int)hdc;
        if (openAdapter(open) >= 0)
        {
            DeleteDC(hdc);
            *outAdapter = open[1];
            *outSourceId = open[4];
            return 0;
        }
        DeleteDC(hdc);
    }
    return 0x80004005;
}

// Caller (0x00A1E480 in the original), reduced to the part that matters.
int Caller(EnumDisplayDevicesAFn enumDevices, OpenAdapterFromHdcFn openAdapter)
{
    unsigned int adapter;
    unsigned int sourceId;
    if (FUN_00A1E2D0(enumDevices, &adapter, &sourceId, openAdapter) != 0)
        return 0;
    return adapter + sourceId;
}
