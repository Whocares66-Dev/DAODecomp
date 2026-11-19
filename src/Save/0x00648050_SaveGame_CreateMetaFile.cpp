// Candidate for 0x00648050 SaveGame::CreateMetaFile.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Gff4 {
class File {
public:
    void SetFileTypeAndVersion(unsigned int a, unsigned int b);
    void SetPlatform(unsigned int p);
};
class RootedFile : public File {
public:
    RootedFile();
    ~RootedFile();
    char pad[0x34];
};
}

void* operator_new(unsigned int size);
void operator_delete(void* p);

class SaveGame {
public:
    void CreateMetaFile();
    unsigned char BuildMetaTemplate(void* file);
    char pad0[0x0C];
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    std::wstring characterFolderName;
};

// FUNCTION: 0x00648050
void SaveGame::CreateMetaFile()
{
    Gff4::RootedFile* old = metaFile;
    if (old != 0) {
        old->~RootedFile();
        operator_delete(old);
        metaFile = 0;
    }
    metaFile = new Gff4::RootedFile();
    if (metaFile != 0) {
        metaFile->SetFileTypeAndVersion(0x544d5653, 0x312e3156);
        metaFile->SetPlatform(0x20204350);
        BuildMetaTemplate(metaFile);
    }
}
