#include <string.h>
#include "Gff4/TypeWord.h"
#include <vector>
// Restore inline construction and cleanup omitted by the recovered declaration.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end
// Isolate independent legacy declarations in the rooted-file header.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef vector
#include "CGameObject.h"

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}
namespace Gff4 {
unsigned int __cdecl DefineMapLocationStruct(void* schemaBuilder);
}

// FUNCTION: 0x007F81A0
unsigned int __cdecl Gff4::DefineMapLocationStruct(void* schemaBuilder)
{
    Template t(0x4c50414d);
    reinterpret_cast<void (__cdecl *)(void*, void*)>(&CGameObject::DefineObjectIdField)(&t, schemaBuilder);
    AddFieldInline(t, 0x419e, 0x11);
    AddFieldInline(t, 0x4193, 0xe);
    AddFieldInline(t, 0x4194, 1);
    AddFieldInline(t, 0x4199, 1);
    AddFieldInline(t, 0x4195, 1);
    AddFieldInline(t, 0x4198, 1);
    return ((RootedFile*)schemaBuilder)->AddTemplate(&t);
}
