#include <windows.h>

// Loads the IME library and resolves its entry points.
// FUNCTION: 0x0094D2C0
void* __fastcall FUN_0094D2C0(void** p)
{
    p[7] = LoadLibraryA("imm32.dll");
    if (p[7]) {
        p[0] = (void*)GetProcAddress((HMODULE)p[7], "ImmGetContext");
        p[1] = (void*)GetProcAddress((HMODULE)p[7], "ImmReleaseContext");
        p[2] = (void*)GetProcAddress((HMODULE)p[7], "ImmGetCompositionStringA");
        p[3] = (void*)GetProcAddress((HMODULE)p[7], "ImmGetCompositionStringW");
        p[4] = (void*)GetProcAddress((HMODULE)p[7], "ImmIsUIMessageA");
        p[5] = (void*)GetProcAddress((HMODULE)p[7], "ImmIsUIMessageW");
        p[6] = (void*)GetProcAddress((HMODULE)p[7], "ImmGetDefaultIMEWnd");
        p[8] = 0;
    } else {
        p[8] = (void*)GetLastError();
    }
    return p;
}
