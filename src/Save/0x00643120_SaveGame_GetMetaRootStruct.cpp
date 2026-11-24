#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"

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
        Gff4::BlockRef r = metaFile->GetRootRef();
        if (r.block != 0) {
            *(Gff4::BlockRef*)outHandle = r;
            return;
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
