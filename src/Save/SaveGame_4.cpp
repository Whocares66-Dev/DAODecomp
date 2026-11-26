#include "ECBase/ECString.h"
#include "SaveGame.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
class Aliases {
public:
    static unsigned int Get();
    const ECBase::ECString* Find(const ECBase::ECString& name);
};
}

void* operator new(unsigned int size);
void operator delete(void* p);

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

// From src/Save/0x00645FC0_SaveGame_CreateCharacterFolder.cpp
// FUNCTION: 0x00645FC0
bool SaveGame::CreateCharacterFolder()
{
    if (characterFolderName.empty()) {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder(((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(L"PLAYERS")->c_str());
    folder.append(characterFolderName.c_str());
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}

// From src/Save/0x006489A0_SaveGame_CreateFile.cpp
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
            Gff4::BlockRef structField;
            void* handle[3];
            Gff4::BlockRef rootRef = saveFile->GetRootRef();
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
