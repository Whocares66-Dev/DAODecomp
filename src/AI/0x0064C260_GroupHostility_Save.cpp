#include <string.h>
#include <vector>
// Complete the cleanup declarations omitted by the verified specialization.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#define GetView() GetView() const; ~Template() throw() {} View HeaderGetView()
#include "Gff4/Template.h"
#undef GetView
#undef Z
#undef Flag
#undef end
// RootedFile's private vector model is independent of the standard vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
// HostilityRow exposes only an opaque schema pointer; isolate its schema model.
extern "C" void __cdecl _invalid_parameter_noinfo();
#define Gff4 HostilityRowSchema
#include "HostilityRow.h"
#undef Gff4

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template* parent, unsigned int id, unsigned int v) { parent->AddField(id, Gff4::FieldType(v)); }

class GroupHostility {
public:
    static void Save(Gff4::Template* parent, Gff4::RootedFile* file);
};

// FUNCTION: 0x0064C260
void GroupHostility::Save(Gff4::Template* parent, Gff4::RootedFile* file)
{
    Gff4::Template local(0x31474d47);
    reinterpret_cast<void (__cdecl *)(void*, Gff4::RootedFile*)>(&HostilityRow::DefineSaveStruct)(&local, file);
    AddFieldInline(parent, 0x4042, file->AddTemplate(&local) | 0xc0000000);
}


