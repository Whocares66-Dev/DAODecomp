// Candidate for 0x006489A0 SaveGame::CreateFile.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate the header's minimal vector from ECString's VC8 STL declarations.
#define vector RootedFileVector
// Complete the nonvirtual File declarations omitted by the verified header.
#define ReadTemplates(...) ReadTemplates(__VA_ARGS__); void SetFileTypeAndVersion(unsigned int type, unsigned int version); void SetPlatform(unsigned int platform); void GetRootRef(void* out)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef ReadTemplates
#undef vector
void* operator new(unsigned int size);
void operator delete(void* p);

namespace ECBase {

}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void GetStructField(void* out, unsigned int id);
    void GetReferenceField(void* out, unsigned int id);
    bool IsReferenceNull();
    void AllocateReferenced();
    void ResolveReference(void* out);
};
}

class SaveGame {
public:
    void CreateFile();
    unsigned char BuildRootTemplate(void* file);
    void StampVersion();
    int pad0[4];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    ECBase::ECString characterFolderName;
};

// FUNCTION: 0x006489A0
void SaveGame::CreateFile()
{
    if (saveFile != 0) {
        delete saveFile;
        saveFile = 0;
    }
    characterFolderName.Assign(L"");
    saveFile = new Gff4::RootedFile();
    if (saveFile != 0) {
        saveFile->SetFileTypeAndVersion(0x45564153, 0x312e3156);
        saveFile->SetPlatform(0x20204350);
        if (BuildRootTemplate(saveFile) != 0) {
            Gff4::BlockRef refField;
            Gff4::BlockRef rootRef;
            Gff4::BlockRef structField;
            void* handle[3];
            saveFile->GetRootRef(&rootRef);
            if (rootRef.a != 0) {
                rootRef.GetStructField(&structField, 0x3e82);
                if (structField.a != 0) {
                    structField.GetReferenceField(&refField, 0x3f50);
                    if (refField.a != 0) {
                        if (refField.IsReferenceNull()) {
                            refField.AllocateReferenced();
                            refField.ResolveReference(handle);
                        }
                    }
                }
            }
            StampVersion();
            return;
        }
        if (saveFile != 0) {
            delete saveFile;
            saveFile = 0;
        }
    }
}

