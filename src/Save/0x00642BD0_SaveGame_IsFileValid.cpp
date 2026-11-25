// Candidate for 0x00642BD0 SaveGame::IsFileValid.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

#include "SaveGame.h"


// FUNCTION: 0x00642BD0
bool SaveGame::IsFileValid()
{
    if (saveFile != 0) {
        return saveFile->IsRootBlockValid();
    }
    return true;
}
