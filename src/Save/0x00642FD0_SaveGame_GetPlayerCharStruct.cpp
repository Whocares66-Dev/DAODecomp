// Candidate for 0x00642FD0 SaveGame::GetPlayerCharStruct.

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
    void GetPlayerCharStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00642FD0
void SaveGame::GetPlayerCharStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.a != 0) {
            Gff4::BlockRef r;
            root.GetStructField(&r, 0x3e82);
            if (r.a != 0) {
                *(Gff4::BlockRef*)outHandle = r;
                return;
            }
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
