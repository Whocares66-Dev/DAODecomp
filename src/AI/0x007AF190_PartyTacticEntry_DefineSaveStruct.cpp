#include <string.h>
#include <vector>

// RootedFile.h supplies a separate single-parameter vector declaration.
#define vector FileVector
#include "Gff4/RootedFile.h"
#undef vector

// Supply the inline field-word constructors and vector cleanup used at this call site.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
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
    : unkC(0), fields((memset(&templateId, 0, 16), 0))
{
    templateId = id;
}
class PartyTacticEntry {
public:
    static unsigned int DefineSaveStruct(Gff4::RootedFile* file);
};

__forceinline void AddSaveField(Gff4::Template& local, unsigned int id, unsigned int value)
{
    local.AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x007AF190
unsigned int PartyTacticEntry::DefineSaveStruct(Gff4::RootedFile* file)
{
    Gff4::Template local(0x31455450);
    AddSaveField(local, 0x41b9, 0);
    AddSaveField(local, 0x41ba, 0);
    AddSaveField(local, 0x41bb, 2);
    AddSaveField(local, 0x41bc, 5);
    AddSaveField(local, 0x41bd, 5);
    AddSaveField(local, 0x41c5, 0xe);
    AddSaveField(local, 0x41c6, 0xe);
    AddSaveField(local, 0x41b2, 4);
    AddSaveField(local, 0x41b3, 4);
    return file->AddTemplate(&local);
}
