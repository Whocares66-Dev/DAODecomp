#include <string.h>
// RootedFile's legacy vector declaration is independent of Template's VC8 vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Complete the verified vector specialization's cleanup declarations.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Flag
#undef Z
#undef end
inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value) {
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}
class CAmbientDialogManager {
public:
    static int DefineSaveStruct(Gff4::Template* param_1, Gff4::RootedFile* param_2);
};

// FUNCTION: 0x006FECA0
int CAmbientDialogManager::DefineSaveStruct(Gff4::Template* param_1, Gff4::RootedFile* param_2)
{
    Gff4::Template local(0x44424d41);
    AddFieldInline(local, 0x4093, 4);
    AddFieldInline(local, 0x4094, 4);
    AddFieldInline(local, 0x4095, 0xe);
    AddFieldInline(local, 0x4096, 4);
    unsigned int r = param_2->AddTemplate(&local);
    AddFieldInline(*param_1, 0x4092, r | 0xc0000000);
    return 0;
}