// Candidate for 0x006488A0 SaveGame::ParseData.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}

#include "SaveGame.h"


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
    bool ok = file->Load(fileBuffer, unkC);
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
                unkC = 0;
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
