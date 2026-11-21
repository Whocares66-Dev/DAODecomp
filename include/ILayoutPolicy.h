#pragma once

#include <stdarg.h>
#include <stddef.h>

class ILayoutPolicy {
public:
    virtual ~ILayoutPolicy();  // slot 0, 0x005CB830
    ILayoutPolicy() : unk4(0) {}
    virtual void Decide() = 0;
    static void* __cdecl Create(int kind, ...);
    int unk4;  // +0x4 base-of-matched, 2 files; also: int baseUnk4 (base-of-matched, 2 files)
};
