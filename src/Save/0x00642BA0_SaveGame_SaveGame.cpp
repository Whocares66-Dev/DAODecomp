// Candidate for 0x00642BA0 SaveGame::SaveGame.

namespace std {
class wstring {
public:
    wstring();
};
}

namespace Gff4 {
class RootedFile;
}

class SaveGame {
public:
    SaveGame();
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    std::wstring characterFolderName;
};

// FUNCTION: 0x00642BA0
SaveGame::SaveGame()
    : beginSaveClock(0), fileBuffer(0), fileSize(0), saveFile(0), metaFile(0)
{
}
