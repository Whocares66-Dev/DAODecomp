#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h"

typedef void (__thiscall Gff4::Template::*FieldAdder)(unsigned int, Gff4::FieldType);
typedef void (__thiscall Gff4::Template::*AppearanceFieldAdder)(unsigned int, Gff4::FieldType);

class SaveGame {
public:
    Gff4::BlockRef GetRootStruct();
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// From src/Save/0x00643180_SaveGame_GetRootStruct.cpp
// FUNCTION: 0x00643180
Gff4::BlockRef SaveGame::GetRootStruct()
{
    if (saveFile != 0) {
        return saveFile->GetRootRef();
    }
    return Gff4::BlockRef(0, 0, 0);
}

// From src/Save/0x00749FA0_SaveGame_AddAppearanceCommonFields.cpp
// FUNCTION: 0x00749FA0
void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer)
{
    AppearanceFieldAdder addField = reinterpret_cast<AppearanceFieldAdder>(
        static_cast<FieldAdder>(&Gff4::Template::AddField));
    (tmpl->*addField)(0x3fc4, Gff4::FieldType(8));
    (tmpl->*addField)(0x3fc5, Gff4::FieldType(0));
    (tmpl->*addField)(0x3fc6, Gff4::FieldType(0x80000000));
}
