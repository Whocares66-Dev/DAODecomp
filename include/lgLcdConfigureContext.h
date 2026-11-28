#pragma once

#include <windows.h>

typedef DWORD(WINAPI *lgLcdOnConfigureCB)(int, void *);

struct lgLcdConfigureContext
{
    lgLcdOnConfigureCB configCallback;
    void *configContext;
};
