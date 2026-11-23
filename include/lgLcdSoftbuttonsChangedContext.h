#pragma once

#include <windows.h>

struct lgLcdSoftbuttonsChangedContext {
    DWORD (WINAPI *softbuttonsChangedCallback)(int, DWORD, void*);
    void* softbuttonsChangedContext;
};
