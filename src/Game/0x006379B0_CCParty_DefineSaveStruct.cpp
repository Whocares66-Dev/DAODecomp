#include <string.h>
// Isolate the rooted-file header's single-parameter vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline operations needed by this save-schema call site.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } \
    FieldType(unsigned int word) : value(word) {} \
    FieldType(const FieldType& word) : value(word.value) {} \
    bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

namespace CGameObject { void __cdecl DefineObjectIdField(void* saveTemplate, void* registry); }
namespace SaveSchema { unsigned int __cdecl MakeCRL1Template(void* registry); }
namespace PlotManager { unsigned int __cdecl BuildSaveTemplate(void* registry); }
namespace Inventory { void __cdecl SaveSchema(Gff4::Template* schema, void* arg2); }

class CCParty {
public:
    static int DefineSaveStruct(Gff4::RootedFile* param_1);
};

// FUNCTION: 0x006379B0
int CCParty::DefineSaveStruct(Gff4::RootedFile* param_1)
{
    Gff4::Template t8(0x59545250);
    CGameObject::DefineObjectIdField(&t8, param_1);
    AddFieldInline(t8, 0x3f4c, SaveSchema::MakeCRL1Template(param_1) | 0xc0000000);
    unsigned int v;
    v = PlotManager::BuildSaveTemplate(param_1);
    AddFieldInline(t8, 0x4010, v | 0x40000000);
    AddFieldInline(t8, 0x4077, 0x80000004);
    Inventory::SaveSchema(&t8, param_1);
    AddFieldInline(t8, 0x3f96, 4);
    AddFieldInline(t8, 0x3f8e, 4);
    AddFieldInline(t8, 0x3fa3, 0);
    AddFieldInline(t8, 0x3fa4, 0);
    AddFieldInline(t8, 0x3fa5, 0);
    AddFieldInline(t8, 0x3fa6, 0);
    AddFieldInline(t8, 0x3fb6, 8);
    AddFieldInline(t8, 0x3f92, 4);
    AddFieldInline(t8, 0x3fab, 0);

    Gff4::Template tB(0x56525041);
    AddFieldInline(tB, 0x3f94, 4);
    AddFieldInline(tB, 0x3f95, 5);
    AddFieldInline(tB, 0x3fa9, 0x11);
    v = param_1->AddTemplate(&tB);
    AddFieldInline(t8, 0x3f93, v | 0xc0000000);

    Gff4::Template tA(0x54495450);
    AddFieldInline(tA, 0x3f9c, 4);
    AddFieldInline(tA, 0x3f9d, 4);
    AddFieldInline(tA, 0x3f9e, 4);
    AddFieldInline(tA, 0x3f9f, 4);
    v = param_1->AddTemplate(&tA);
    AddFieldInline(t8, 0x3fa0, v | 0xc0000000);

    Gff4::Template tC(0x494e5450);
    AddFieldInline(tC, 0x3fa1, 4);
    v = param_1->AddTemplate(&tC);
    AddFieldInline(t8, 0x3fa2, v | 0xc0000000);

    return param_1->AddTemplate(&t8);
}

