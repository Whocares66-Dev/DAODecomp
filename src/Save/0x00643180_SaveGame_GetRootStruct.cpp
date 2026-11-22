// Candidate for 0x00643180 SaveGame::GetRootStruct.

// The verified File header omits this nonvirtual declaration.
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); void GetRootRef(void* out)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates

class SaveGame {
public:
    void* GetRootStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00643180
void* SaveGame::GetRootStruct(void* outHandle)
{
    if (saveFile != 0) {
        saveFile->GetRootRef(outHandle);
        return outHandle;
    }
    int* h = (int*)outHandle;
    h[0] = 0;
    h[1] = 0;
    h[2] = 0;
    return outHandle;
}
