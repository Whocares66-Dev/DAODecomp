// Candidate for 0x00642F60 SaveGame::GetPartyListStruct.

namespace Gff4 {
struct BlockRef {
    void* a;
    int b;
    int c;
    void GetStructField(void* out, unsigned int id);
};
class File {
public:
    BlockRef GetRootRef();
};
class RootedFile : public File {
};
}

class SaveGame {
public:
    void GetPartyListStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00642F60
void SaveGame::GetPartyListStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.a != 0) {
            Gff4::BlockRef party;
            root.GetStructField(&party, 0x3e83);
            if (party.a != 0) {
                *(Gff4::BlockRef*)outHandle = party;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
