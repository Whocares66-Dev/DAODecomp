#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"

class SaveGame {
public:
    void GetCampaignStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00642EF0
void SaveGame::GetCampaignStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef s = root.GetStructField(0x3e80);
            if (s.block != 0) {
                *(Gff4::BlockRef*)outHandle = s;
                return;
            }
        }
    }
    Gff4::BlockRef* out = (Gff4::BlockRef*)outHandle;
    out->block = 0;
    out->unk4 = 0;
    out->offset = 0;
}
