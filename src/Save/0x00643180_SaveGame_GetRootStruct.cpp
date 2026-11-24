#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"

class SaveGame {
public:
    Gff4::BlockRef GetRootStruct();
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00643180
Gff4::BlockRef SaveGame::GetRootStruct()
{
    if (saveFile != 0) {
        return saveFile->GetRootRef();
    }
    return Gff4::BlockRef(0, 0, 0);
}
