#ifndef INC_IMEImm32Dll_H
#define INC_IMEImm32Dll_H

#include "GTypes.h"

#if defined(GFC_OS_WIN32) && !defined(GFC_NO_BUILTIN_KOREAN_IME) &&            \
    !defined(GFC_NO_IME_SUPPORT)
#include <windows.h>
#include <Imm.h>

class GFxIMEImm32Dll {
  typedef HIMC(WINAPI *ImmGetContextPtrType)(HWND);
  typedef BOOL(WINAPI *ImmReleaseContextPtrType)(HWND, HIMC);
  typedef LONG(WINAPI *ImmGetCompositionStringAPtrType)(HIMC, DWORD, LPVOID,
                                                        DWORD);
  typedef LONG(WINAPI *ImmGetCompositionStringWPtrType)(HIMC, DWORD, LPVOID,
                                                        DWORD);
  typedef BOOL(WINAPI *ImmIsUIMessageAPtrType)(HWND, UINT, WPARAM, LPARAM);
  typedef BOOL(WINAPI *ImmIsUIMessageWPtrType)(HWND, UINT, WPARAM, LPARAM);
  typedef HWND(WINAPI *ImmGetDefaultIMEWndPtrType)(HWND);

  ImmGetContextPtrType ImmGetContextPtr;
  ImmReleaseContextPtrType ImmReleaseContextPtr;
  ImmGetCompositionStringAPtrType ImmGetCompositionStringAPtr;
  ImmGetCompositionStringWPtrType ImmGetCompositionStringWPtr;
  ImmIsUIMessageAPtrType ImmIsUIMessageAPtr;
  ImmIsUIMessageWPtrType ImmIsUIMessageWPtr;
  ImmGetDefaultIMEWndPtrType ImmGetDefaultIMEWndPtr;
  HMODULE hImm32;
  DWORD ErrorCode;

public:
  GFxIMEImm32Dll() {
    hImm32 = ::LoadLibraryA("imm32.dll");
    if (hImm32) {
      ImmGetContextPtr =
          (ImmGetContextPtrType)::GetProcAddress(hImm32, "ImmGetContext");
      ImmReleaseContextPtr = (ImmReleaseContextPtrType)::GetProcAddress(
          hImm32, "ImmReleaseContext");
      ImmGetCompositionStringAPtr =
          (ImmGetCompositionStringAPtrType)::GetProcAddress(
              hImm32, "ImmGetCompositionStringA");
      ImmGetCompositionStringWPtr =
          (ImmGetCompositionStringWPtrType)::GetProcAddress(
              hImm32, "ImmGetCompositionStringW");
      ImmIsUIMessageAPtr =
          (ImmIsUIMessageAPtrType)::GetProcAddress(hImm32, "ImmIsUIMessageA");
      ImmIsUIMessageWPtr =
          (ImmIsUIMessageWPtrType)::GetProcAddress(hImm32, "ImmIsUIMessageW");
      ImmGetDefaultIMEWndPtr = (ImmGetDefaultIMEWndPtrType)::GetProcAddress(
          hImm32, "ImmGetDefaultIMEWnd");
      ErrorCode = 0;
    } else {
      ErrorCode = GetLastError();
    }
  }
  ~GFxIMEImm32Dll() {
    if (hImm32)
      ::FreeLibrary(hImm32);
  }
  bool IsAvailable() const { return hImm32 != NULL; }
  UInt32 GetErrorCode() const { return (UInt32)ErrorCode; }
  void ResetErrorCode() { ErrorCode = 0; }

  HIMC ImmGetContext(HWND hwndArg) {
    return (ImmGetContextPtr) ? ImmGetContextPtr(hwndArg) : (HIMC)0;
  }
  BOOL ImmReleaseContext(HWND hwndArg, HIMC himcArg) {
    return (ImmReleaseContextPtr) ? ImmReleaseContextPtr(hwndArg, himcArg)
                                  : FALSE;
  }
  LONG ImmGetCompositionStringA(HIMC himcArg, DWORD p1Arg, LPVOID p2Arg,
                                DWORD p3Arg) {
    return (ImmGetCompositionStringAPtr)
               ? ImmGetCompositionStringAPtr(himcArg, p1Arg, p2Arg, p3Arg)
               : 0;
  }
  LONG ImmGetCompositionStringW(HIMC himcArg, DWORD p1Arg, LPVOID p2Arg,
                                DWORD p3Arg) {
    return (ImmGetCompositionStringWPtr)
               ? ImmGetCompositionStringWPtr(himcArg, p1Arg, p2Arg, p3Arg)
               : 0;
  }
  BOOL ImmIsUIMessageA(HWND hwndArg, UINT p1Arg, WPARAM p2Arg, LPARAM p3Arg) {
    return (ImmIsUIMessageAPtr)
               ? ImmIsUIMessageAPtr(hwndArg, p1Arg, p2Arg, p3Arg)
               : FALSE;
  }
  BOOL ImmIsUIMessageW(HWND hwndArg, UINT p1Arg, WPARAM p2Arg, LPARAM p3Arg) {
    return (ImmIsUIMessageWPtr)
               ? ImmIsUIMessageWPtr(hwndArg, p1Arg, p2Arg, p3Arg)
               : FALSE;
  }
  HWND ImmGetDefaultIMEWnd(HWND hwndArg) {
    return (ImmGetDefaultIMEWndPtr) ? ImmGetDefaultIMEWndPtr(hwndArg) : (HWND)0;
  }
};
#endif
#endif
