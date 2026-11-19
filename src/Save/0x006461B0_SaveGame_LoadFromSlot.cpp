namespace std {
class wstring {
public:
    wchar_t buf[8];
    int size;
    int res;
    int pad;
    wstring() {}
    ~wstring();
    void operator=(const wstring& s);
};
}

namespace Gff4 {
class RootedFile;
}

class SaveGame {
public:
    bool LoadFromSlot(std::wstring* character, int slot, int kind);
    bool Read(std::wstring* path);
    static std::wstring FindSave(std::wstring* character, int slot, int kind);
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    std::wstring characterFolderName;
};

// FUNCTION: 0x006461B0
bool SaveGame::LoadFromSlot(std::wstring* character, int slot, int kind)
{
    if (character->res != 0) {
        std::wstring out = FindSave(character, slot, kind);
        if ((unsigned int)out.res > 0) {
            if (Read(&out)) {
                characterFolderName = *character;
                return true;
            }
        }
    }
    return false;
}
