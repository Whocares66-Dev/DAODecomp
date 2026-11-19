// Candidate for 0x006488A0 SaveGame::ParseData.

namespace Gff4 {
class RootedFile {
public:
    char pad0[0x34];
    RootedFile();
    ~RootedFile();
    bool Load(const void* data, unsigned int size);
};
}

class SaveGame {
public:
    bool ParseData();
    bool IsFileValid();
    bool PrepareTemplates();
    char pad0[0x8];
    unsigned char* fileBuffer;
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x006488A0
bool SaveGame::ParseData()
{
    Gff4::RootedFile* old = saveFile;
    if (old != 0) {
        delete old;
        saveFile = 0;
    }
    Gff4::RootedFile* file = new Gff4::RootedFile();
    saveFile = file;
    bool ok = file->Load(fileBuffer, fileSize);
    if (ok) {
        ok = IsFileValid();
        if (!ok) {
            if (saveFile != 0) {
                delete saveFile;
                saveFile = 0;
            }
        } else {
            ok = PrepareTemplates();
            if (ok) {
                if (fileBuffer != 0) {
                    delete fileBuffer;
                    fileBuffer = 0;
                }
                fileSize = 0;
                return ok;
            }
        }
    }
    if (saveFile != 0) {
        delete saveFile;
        saveFile = 0;
    }
    return ok;
}
