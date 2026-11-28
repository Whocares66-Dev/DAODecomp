#include <windows.h>
#include <stdio.h>
#include <string.h>

// Vista's 32-bit kernel-thunk ABI, loaded dynamically through gdi32.
typedef UINT D3DKMT_HANDLE;
typedef UINT D3DDDI_VIDEO_PRESENT_SOURCE_ID;
typedef LONG NTSTATUS;

typedef BOOL(WINAPI *PFN_EnumDisplayDevicesA)(LPCSTR, DWORD, PDISPLAY_DEVICEA, DWORD);

typedef struct _D3DKMT_OPENADAPTERFROMHDC
{
    HDC hDc;
    D3DKMT_HANDLE hAdapter;
    LUID AdapterLuid;
    D3DDDI_VIDEO_PRESENT_SOURCE_ID VidPnSourceId;
} D3DKMT_OPENADAPTERFROMHDC;

typedef struct _D3DKMT_ESCAPE
{
    D3DKMT_HANDLE hAdapter;
    D3DKMT_HANDLE hDevice;
    UINT Type;
    UINT Flags;
    VOID *pPrivateDriverData;
    UINT PrivateDriverDataSize;
    D3DKMT_HANDLE hContext;
} D3DKMT_ESCAPE;

typedef NTSTATUS(APIENTRY *PFN_D3DKMTOpenAdapterFromHdc)(D3DKMT_OPENADAPTERFROMHDC *);
typedef NTSTATUS(APIENTRY *PFN_D3DKMTEscape)(const D3DKMT_ESCAPE *);

struct AtiEscapeInput
{
    DWORD headerSize;
    DWORD command;
    DWORD unk08;
    DWORD unk0C;
    DWORD payloadSize;
    DWORD unk14;
    DWORD unk18[14];
};

struct AtiEscapeOutput
{
    DWORD unk00;
    volatile DWORD gpuCount;
    DWORD unk08[78];
};

struct AtiVistaPrivateData
{
    DWORD headerSize;
    DWORD unk04;
    DWORD unk08;
    DWORD unk0C;
    ULONGLONG headerPad[14];
    DWORD inputSize;
    AtiEscapeInput input;
    DWORD outputSize;
    AtiEscapeOutput output;
};

typedef char OpenAdapterRequestSize[sizeof(D3DKMT_OPENADAPTERFROMHDC) == 20 ? 1 : -1];
typedef char EscapeRequestSize[sizeof(D3DKMT_ESCAPE) == 28 ? 1 : -1];
typedef char PrivateDataSize[sizeof(AtiVistaPrivateData) == 536 ? 1 : -1];

// Opens the primary display adapter via D3DKMTOpenAdapterFromHdc.
// File-local in the original TU, with an output pointer passed in EBX.
static HRESULT FUN_00A1E2D0(PFN_EnumDisplayDevicesA pfnEnumDisplayDevicesA, D3DKMT_HANDLE *pAdapter,
                            D3DDDI_VIDEO_PRESENT_SOURCE_ID *pVidPnSourceId,
                            PFN_D3DKMTOpenAdapterFromHdc pfnOpenAdapterFromHdc)
{
    *pAdapter = 0;
    *pVidPnSourceId = 0;

    DISPLAY_DEVICEA dd;
    memset(&dd, 0, sizeof(dd));
    dd.cb = sizeof(dd);

    DWORD i = 0;
    while (pfnEnumDisplayDevicesA(NULL, i, &dd, 0))
    {
        if (dd.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE)
            break;
        ++i;
    }

    HDC hdc = CreateDCA(NULL, dd.DeviceName, NULL, NULL);
    if (hdc)
    {
        D3DKMT_OPENADAPTERFROMHDC openAdapter;
        openAdapter.hDc = hdc;
        if (pfnOpenAdapterFromHdc(&openAdapter) >= 0)
        {
            DeleteDC(hdc);
            *pAdapter = openAdapter.hAdapter;
            *pVidPnSourceId = openAdapter.VidPnSourceId;
            return S_OK;
        }
        DeleteDC(hdc);
    }
    return E_FAIL;
}

// Queries the AMD GPU count on Windows Vista+ using D3DKMTEscape.
// FUNCTION: 0x00A1E480
int FUN_00A1E480(int *pGpuCount)
{
    HMODULE hUser32;
    HMODULE hGdi32;
    struct
    {
        PFN_EnumDisplayDevicesA enumDevices;
        D3DKMT_ESCAPE escape;
    } query;
    PFN_D3DKMTEscape pfnEscape;
    PFN_D3DKMTOpenAdapterFromHdc pfnOpenAdapter;
    D3DKMT_HANDLE hAdapter = 0;
    D3DDDI_VIDEO_PRESENT_SOURCE_ID vidPnSourceId = 0;
    int result = 0;

    hUser32 = LoadLibraryA("user32.dll");
    if (!hUser32)
    {
        printf("ERROR: Could Not Load user32.dll\n");
        return 0;
    }

    query.enumDevices = (PFN_EnumDisplayDevicesA)GetProcAddress(hUser32, "EnumDisplayDevicesA");
    if (!query.enumDevices)
    {
        FreeLibrary(hUser32);
        printf("ERROR: Could Not Find Required procs in user32.dll\n");
        return 0;
    }

    hGdi32 = LoadLibraryA("gdi32.dll");
    if (!hGdi32)
    {
        printf("ERROR: Could Not Load gdi32.dll\n");
        return 0;
    }

    pfnEscape = (PFN_D3DKMTEscape)GetProcAddress(hGdi32, "D3DKMTEscape");
    pfnOpenAdapter = (PFN_D3DKMTOpenAdapterFromHdc)GetProcAddress(hGdi32, "D3DKMTOpenAdapterFromHdc");

    if (!pfnEscape || !pfnOpenAdapter)
    {
        printf("ERROR: \n");
        if (!pfnEscape)
            printf("\tCould Not Find D3DKMTEscape in gdi32.dll\n");
        if (!pfnOpenAdapter)
            printf("\tCould Not Find D3DKMTOpenAdapterFromHdc in gdi32.dll\n");
        return E_FAIL;
    }

    if (FUN_00A1E2D0(query.enumDevices, &hAdapter, &vidPnSourceId, pfnOpenAdapter) != S_OK)
    {
        FreeLibrary(hUser32);
        FreeLibrary(hGdi32);
        printf("ERROR: Could Not Get Primary Adapter Handle\n");
        return 0;
    }

    AtiVistaPrivateData privateData;
    memset(&privateData, 0, sizeof(privateData));
    privateData.outputSize = sizeof(AtiEscapeOutput);
    privateData.output.unk00 = sizeof(AtiEscapeOutput);

    memset(&query.escape, 0, sizeof(query.escape));
    privateData.headerSize = 0x80;
    privateData.unk04 = 0x10000;
    privateData.unk08 = 0x03000003;
    privateData.inputSize = sizeof(AtiEscapeInput);
    privateData.input.headerSize = 0x10;
    privateData.input.command = 0x400134;
    privateData.input.unk08 = 0;
    privateData.input.unk0C = 0;
    privateData.input.payloadSize = 0x40;
    privateData.input.unk14 = 1;

    query.escape.hAdapter = hAdapter;
    query.escape.pPrivateDriverData = &privateData;
    query.escape.PrivateDriverDataSize = sizeof(privateData);
    query.escape.Type = 0;

    if (pfnEscape(&query.escape) >= 0)
    {
        *pGpuCount = privateData.output.gpuCount;
        result = 1;
    }

    FreeLibrary(hUser32);
    FreeLibrary(hGdi32);
    return result;
}
