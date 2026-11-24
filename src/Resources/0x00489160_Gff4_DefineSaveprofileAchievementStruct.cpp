#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
    int __fastcall DefineSaveprofileAchievementStruct(void* context, void*, RootedFile* file);
    void __stdcall DefineSaveprofileAchievementStructFields(void* builder, void* file);
}

// FUNCTION: 0x00489160
int __fastcall Gff4::DefineSaveprofileAchievementStruct(void* context, void*, RootedFile* file)
{
    Template t(0x56484341);
    typedef void (__thiscall *DefineFields)(void*, void*, void*);
    ((DefineFields)DefineSaveprofileAchievementStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}
