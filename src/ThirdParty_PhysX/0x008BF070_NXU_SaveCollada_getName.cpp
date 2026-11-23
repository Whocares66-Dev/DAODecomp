#include <stdio.h>
namespace NXU {
class StringCollection { public: const char* getGlobalStr(const char*, bool*); };
class SaveCollada { public: static const char* __stdcall getName(const char*, int, int); };
}
extern NXU::StringCollection DAT_00C3EC1C;
// FUNCTION: 0x008BF070
const char* __stdcall NXU::SaveCollada::getName(const char* name, int suffix, int index)
{
    char buffer[512];
    bool found;
    if (suffix)
        sprintf(buffer, "%s%d_%d", name, index, suffix);
    else
        sprintf(buffer, "%s%d", name, index);
    return DAT_00C3EC1C.getGlobalStr(buffer, &found);
}

