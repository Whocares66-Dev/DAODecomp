// Candidate for 0x00643180 SaveGame::GetRootStruct.

namespace Gff4 {
class File {
public:
    void GetRootRef(void* out);
};
class RootedFile : public File {
};
}

class SaveGame {
public:
    void* GetRootStruct(void* outHandle);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00643180
void* SaveGame::GetRootStruct(void* outHandle)
{
    if (saveFile != 0) {
        saveFile->GetRootRef(outHandle);
        return outHandle;
    }
    int* h = (int*)outHandle;
    h[0] = 0;
    h[1] = 0;
    h[2] = 0;
    return outHandle;
}
