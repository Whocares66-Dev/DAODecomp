#include <vector>
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
int __stdcall DefineSaveprofileProfileStructFields(void* builder, void* file);
}

// FUNCTION: 0x00487670
int __stdcall Gff4::DefineSaveprofileProfileStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x6594, Gff4::FieldType(0xe));
    t->AddField(0x6595, Gff4::FieldType(0x80000000));
    return ((Gff4::RootedFile*)file)->AddTemplate(builder);
}
