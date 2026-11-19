namespace Gff4 {
class BlockRef {
public:
    unsigned int a;
    unsigned int b;
    unsigned int c;
    void GetStructField(void* out, unsigned int id);
};
typedef BlockRef Ref;
class File {
public:
    Ref GetRootRef();
};
class RootedFile : public File {
};
}

class SaveGame {
public:
    void GetStorySoFarStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x006431B0
void SaveGame::GetStorySoFarStruct(void* outHandle)
{
    if (saveFile != 0) {
        Gff4::Ref root = saveFile->GetRootRef();
        if (root.a != 0) {
            Gff4::Ref story;
            root.GetStructField(&story, 0x3e88);
            if (story.a != 0) {
                unsigned int* o = (unsigned int*)outHandle;
                o[0] = story.a;
                o[1] = story.b;
                o[2] = story.c;
                return;
            }
        }
    }
    unsigned int* o = (unsigned int*)outHandle;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
}
