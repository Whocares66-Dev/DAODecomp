// Candidate for 0x00643040 SaveGame::GetGameStateStruct.

namespace Gff4 {
struct BlockRef {
    void* a;
    int b;
    int c;
    void GetStructField(void* out, unsigned int id);
};
}

// Complete the shared File interface with the root-reference accessor.
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); BlockRef GetRootRef()
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates

class SaveGame {
public:
    void GetGameStateStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00643040
void SaveGame::GetGameStateStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef r = saveFile->GetRootRef();
        if (r.a != 0) {
            Gff4::BlockRef s;
            r.GetStructField(&s, 0x3e85);
            if (s.a != 0) {
                *(Gff4::BlockRef*)outHandle = s;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
