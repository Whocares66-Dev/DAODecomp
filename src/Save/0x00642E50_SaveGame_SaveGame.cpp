#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Gff4 {

}

namespace ECMemory {
void operator_delete(void* p);
}

class SaveGame {
public:
    ~SaveGame();
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    std::wstring characterFolderName;
};

// FUNCTION: 0x00642E50
SaveGame::~SaveGame()
{
    Gff4::RootedFile* f = saveFile;
    if (f != 0) {
        f->Gff4::RootedFile::~RootedFile();
        ECMemory::operator_delete(f);
        saveFile = 0;
    }
    Gff4::RootedFile* m = metaFile;
    if (m != 0) {
        m->Gff4::RootedFile::~RootedFile();
        ECMemory::operator_delete(m);
        metaFile = 0;
    }
    unsigned char* b = fileBuffer;
    if (b != 0) {
        ECMemory::operator_delete(b);
        fileBuffer = 0;
    }
}
