#include "Gff4/BlockRef.h"
// Candidate for 0x00642F60 SaveGame::GetPartyListStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

#include "SaveGame.h"


// FUNCTION: 0x00642F60
void SaveGame::GetPartyListStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef party = root.GetStructField(0x3e83);
            if (party.block != 0) {
                *(Gff4::BlockRef*)outHandle = party;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
