#pragma once

#include <windows.h>

// 0x224 bytes (the EnumerateDevices locals in CLCDOutput.cpp)
struct lgLcdDeviceDescExW
{
    DWORD deviceFamilyId;              // +0x0
    WCHAR deviceDisplayName[MAX_PATH]; // +0x4
    DWORD Width;                       // +0x20C
    DWORD Height;                      // +0x210
    DWORD Bpp;                         // +0x214
    DWORD NumSoftButtons;              // +0x218
    DWORD Reserved1;                   // +0x21C
    DWORD Reserved2;                   // +0x220
};
