// Candidate for 0x006430B0 SaveGame::GetVersionStruct.

// Complete the shared File interface with the root accessor used here.
namespace Gff4 { struct BlockRef; }
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); BlockRef GetRootRef()
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates
namespace Gff4 {
struct BlockRef {
    void* a;
    int b;
    int c;
    void GetStructField(BlockRef* out, unsigned int id);
};
}

class SaveGame {
public:
    void GetVersionStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x006430B0
void SaveGame::GetVersionStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.a != 0) {
            Gff4::BlockRef v;
            root.GetStructField(&v, 0x3e84);
            if (v.a != 0) {
                *(Gff4::BlockRef*)outHandle = v;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
