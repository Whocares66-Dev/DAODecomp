// Candidate for 0x00642BD0 SaveGame::IsFileValid.

// Complete the File interface, as in OnlineFeatures::LoadProfileFile.
#define ReadTemplates(...) IsRootBlockValid(); bool ReadTemplates(__VA_ARGS__)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates

class SaveGame {
public:
    bool IsFileValid();
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00642BD0
bool SaveGame::IsFileValid()
{
    if (saveFile != 0) {
        return saveFile->IsRootBlockValid();
    }
    return true;
}
