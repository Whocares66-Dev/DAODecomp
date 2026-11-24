#include <string.h>
#include "Gff4/TypeWord.h"
#include <vector>
// Restore inline construction and cleanup omitted by the recovered declaration.
#include "Gff4/Template.h"
// Isolate independent legacy declarations in the rooted-file header.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef vector
#include "CGameObject.h"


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
