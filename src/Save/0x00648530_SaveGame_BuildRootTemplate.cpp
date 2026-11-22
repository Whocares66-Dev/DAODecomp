#include <string.h>
// Isolate RootedFile's single-parameter vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore inline construction and cleanup without changing the header layout.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } FieldType(unsigned int v) : value(v) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Flag
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

namespace Gff4 {
void * __cdecl DefineModuleStruct(void* gff4);
unsigned int __cdecl DefinePlayerStruct(void* builder);
}

__forceinline void AddRootField(Gff4::Template& t, unsigned id, unsigned v) { t.AddField(id, v); }

class CCArea {
public:
    static void __cdecl BuildSaveTemplate(void* definition_arg);
};

class CCParty {
public:
    static unsigned int __cdecl DefineSaveStruct(void* file);
};

class WorldDatabase {
public:
    static void __cdecl DefineSaveStruct(Gff4::Template* templ, void* registry);
};

class SaveGame {
public:
    unsigned char BuildRootTemplate(void* file);
    unsigned int BuildGameStateTemplate(void* file);
    unsigned int BuildVersionTemplate(void* file);
    unsigned int BuildAddInTemplate(void* file);
    unsigned int BuildStorySoFarTemplate(void* file);
};

// FUNCTION: 0x00648530
unsigned char SaveGame::BuildRootTemplate(void* file)
{
    void* pvVar2 = Gff4::DefineModuleStruct(file);
    CCArea::BuildSaveTemplate(file);
    unsigned int uVar3 = Gff4::DefinePlayerStruct(file);
    unsigned int uVar4 = CCParty::DefineSaveStruct(file);
    unsigned int uVar5 = BuildGameStateTemplate(file);
    unsigned int uVar6 = BuildVersionTemplate(file);
    Gff4::Template local(0);
    AddRootField(local, 0x3e80, (unsigned int)pvVar2 | 0x40000000);
    AddRootField(local, 0x3e81, 0xa000ffff);
    AddRootField(local, 0x3e82, uVar3 | 0x40000000);
    AddRootField(local, 0x3e83, uVar4 | 0x40000000);
    AddRootField(local, 0x3e85, uVar5 | 0x40000000);
    WorldDatabase::DefineSaveStruct(&local, file);
    AddRootField(local, 0x3e84, uVar6 | 0x40000000);
    AddRootField(local, 0x3e86, BuildAddInTemplate(file) | 0xc0000000);
    AddRootField(local, 0x3e88, BuildStorySoFarTemplate(file) | 0x40000000);
    Gff4::RootedFile* rf = (Gff4::RootedFile*)file;
    rf->DefineRootTemplate(&local);
    return rf->CommitRootBlock();
}

