#include "Gff4/BlockRef.h"
// Candidate for 0x00642FD0 SaveGame::GetPlayerCharStruct.

// Complete the partial File interface without changing its shared layout.
namespace Gff4 { struct BlockRef; }
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); BlockRef GetRootRef()
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates
namespace Gff4 {
}

class SaveGame {
public:
    void GetPlayerCharStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00642FD0
void SaveGame::GetPlayerCharStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef r = root.GetStructField(0x3e82);
            if (r.block != 0) {
                *(Gff4::BlockRef*)outHandle = r;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
