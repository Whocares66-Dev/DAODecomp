#include "Gff4/BlockRef.h"
// Candidate for 0x00642FD0 SaveGame::GetPlayerCharStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "SaveGame.h"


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
