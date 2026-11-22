// Candidate for 0x00648050 SaveGame::CreateMetaFile.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}


// The verified header omits the two setters implemented on Gff4::File.
class FileSetters {
public:
    int SetFileTypeAndVersion(int type, int version);
    int SetPlatform(int platform);
};
#pragma comment(linker, "/alternatename:?SetFileTypeAndVersion@FileSetters@@QAEHHH@Z=?SetFileTypeAndVersion@File@Gff4@@QAEHHH@Z")
#pragma comment(linker, "/alternatename:?SetPlatform@FileSetters@@QAEHH@Z=?SetPlatform@File@Gff4@@QAEHH@Z")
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
        (metaFile->*reinterpret_cast<int (Gff4::File::*)(int, int)>(&FileSetters::SetFileTypeAndVersion))(0x544d5653, 0x312e3156);
        (metaFile->*reinterpret_cast<int (Gff4::File::*)(int)>(&FileSetters::SetPlatform))(0x20204350);
        BuildMetaTemplate(metaFile);
    }
}
