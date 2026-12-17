#pragma once

// Free functions defined in LgLcdServerLoader.cpp, declared here once for all users.
struct lgLcdBitmapHeader;
struct lgLcdConnectContextExW;
struct lgLcdDeviceDescExW;
struct lgLcdOpenContext;

unsigned long __stdcall lgLcdConnectExW(::lgLcdConnectContextExW *);

unsigned long __stdcall lgLcdSetDeviceFamiliesToUse(int, int, int);

unsigned long __stdcall lgLcdEnumerateExW(int, int, ::lgLcdDeviceDescExW *);

unsigned long __stdcall lgLcdOpen(::lgLcdOpenContext *);

unsigned long __stdcall lgLcdClose(int);

unsigned long __stdcall lgLcdSetAsLCDForegroundApp(int, int);

int lgLcdInit();

unsigned long __stdcall lgLcdDeInit();

unsigned long __stdcall lgLcdDisconnect(int);

unsigned long __stdcall lgLcdUpdateBitmap(int, const ::lgLcdBitmapHeader *, unsigned long);

unsigned long __stdcall lgLcdReadSoftButtons(int, unsigned long *);
