#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
namespace Gff4 {

}

namespace ECMemory {
}

#include "SaveGame.h"


// FUNCTION: 0x00642E50
SaveGame::~SaveGame()
{
    Gff4::RootedFile* f = saveFile;
    if (f != 0) {
        f->Gff4::RootedFile::~RootedFile();
        ::operator delete(f);
        saveFile = 0;
    }
    Gff4::RootedFile* m = metaFile;
    if (m != 0) {
        m->Gff4::RootedFile::~RootedFile();
        ::operator delete(m);
        metaFile = 0;
    }
    unsigned char* b = fileBuffer;
    if (b != 0) {
        ::operator delete(b);
        fileBuffer = 0;
    }
}
