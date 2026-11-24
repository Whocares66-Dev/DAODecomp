#include <string.h>
// Isolate RootedFile's legacy vector declaration from the VC8 standard library.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline lifetime operations omitted from the vector specialization.
#include "Gff4/Template.h"


static __forceinline void AddFieldInline(Gff4::Template* t, unsigned int id, unsigned int v) { t->AddField(id, Gff4::FieldType(v)); }
class CDataArrays { public: static unsigned int DefineSaveStruct(void* context); };
class CScriptEvent : public CDataArrays { public: static unsigned int DefineSaveStruct(void* context); };
// FUNCTION: 0x0069CCA0
unsigned int CScriptEvent::DefineSaveStruct(void* context)
{
    unsigned int r = CDataArrays::DefineSaveStruct(context);
    Gff4::Template local(0x31454353);
    AddFieldInline(&local, 0x411e, 5);
    AddFieldInline(&local, 0x411f, 4);
    AddFieldInline(&local, 0x4120, 4);
    AddFieldInline(&local, 0x4122, 0xe);
    AddFieldInline(&local, 0x4123, 0x8000000e);
    AddFieldInline(&local, 0x4121, r | 0x40000000);
    return ((Gff4::RootedFile*)context)->AddTemplate(&local);
}


