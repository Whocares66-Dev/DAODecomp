#include "../../include/GFxFileOpener.h"

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
}

void FUN_0090C4A0(char* p, int value, int arg);

// From src/ThirdParty_Scaleform/0x0090CF40_FUN_0090CF40.cpp
// FUNCTION: 0x0090CF40
GSysFile* GFxFileOpener::vfunction2(const char* path) { return new GSysFile(path, 0x21, 0x1b6); }

// From src/ThirdParty_Scaleform/0x0090CF80_FUN_0090CF80.cpp
// FUNCTION: 0x0090CF80
__int64 GFxFileOpener::vfunction3(const char* path) {
    GFileStat stat;
    if (GSysFile::GetFileStat(&stat, path)) return *(__int64*)&stat;
    int minusOne = -1;
    return (__int64)(unsigned int)minusOne | ((__int64)(unsigned int)minusOne << 32);
}

// From src/ThirdParty_Scaleform/0x0090CFC0_FUN_0090CFC0.cpp
// FUNCTION: 0x0090CFC0
GFxFile* GFxFileOpener::OpenFileChecked(const char* name, GFxLog* log)
{
    GFxFile* f = OpenFile(name);
    if (f && !f->IsError())
        return f;
    if (log)
        FUN_0090C4A0((char*)log + 0x14, (int)"Error: GFxLoader failed to open '%s'\n", (int)name);
    if (f)
        f->table->release(f, 0);
    return 0;
}
void GFxFileOpener_EmitRTTI() { GFxFileOpener obj; }

