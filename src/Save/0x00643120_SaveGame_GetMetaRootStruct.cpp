// Candidate for 0x00643120 SaveGame::GetMetaRootStruct.

namespace Gff4 {
struct Ref {
    void* a;
    int b;
    int c;
};
}

// File::GetRootRef is declared by its verified implementation but is not yet
// exposed in RootedFile.h. Add its declaration without changing the layout.
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); Ref GetRootRef()
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates

class SaveGame {
public:
    void GetMetaRootStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00643120
void SaveGame::GetMetaRootStruct(void* outHandle)
{
    if (metaFile != 0) {
        Gff4::Ref r = metaFile->GetRootRef();
        if (r.a != 0) {
            *(Gff4::Ref*)outHandle = r;
            return;
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}

