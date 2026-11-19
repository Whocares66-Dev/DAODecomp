// Candidate for 0x00643120 SaveGame::GetMetaRootStruct.

namespace Gff4 {
struct Ref {
    void* a;
    int b;
    int c;
};
class File {
public:
    Ref GetRootRef();
};
class RootedFile : public File {
};
}

class SaveGame {
public:
    void GetMetaRootStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00643120
void SaveGame::GetMetaRootStruct(void* outHandle)
{
    if (metaFile != 0) {
        Gff4::Ref r = metaFile->GetRootRef();
        if (r.a != 0) {
            *(Gff4::Ref*)outHandle = r;
            return;
        }
    }
    *(int*)outHandle = 0;
    *((int*)outHandle + 1) = 0;
    *((int*)outHandle + 2) = 0;
}
