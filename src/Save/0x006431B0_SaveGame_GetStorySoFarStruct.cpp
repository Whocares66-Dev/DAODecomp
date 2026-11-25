#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"

#include "SaveGame.h"


// FUNCTION: 0x006431B0
void SaveGame::GetStorySoFarStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef story = root.GetStructField(0x3e88);
            if (story.block != 0) {
                unsigned int* o = (unsigned int*)outHandle;
                o[0] = (unsigned int)story.block;
                o[1] = story.unk4;
                o[2] = story.offset;
                return;
            }
        }
    }
    unsigned int* o = (unsigned int*)outHandle;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
}
