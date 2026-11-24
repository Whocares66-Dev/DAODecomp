#include "ECBase/ECString.h"

namespace Gff4 {
class RootedFile;
}

class SaveGame {
public:
    bool LoadFromSlot(ECBase::ECString* character, int slot, int kind);
    bool Read(ECBase::ECString* path);
    static ECBase::ECString FindSave(ECBase::ECString* character, int slot, int kind);
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    ECBase::ECString characterFolderName;
};

// FUNCTION: 0x006461B0
bool SaveGame::LoadFromSlot(ECBase::ECString* character, int slot, int kind)
{
    if (!character->empty()) {
        ECBase::ECString out = FindSave(character, slot, kind);
        if (out.size() > 0) {
            if (Read(&out)) {
                characterFolderName = *character;
                return true;
            }
        }
    }
    return false;
}
