#include <string.h>
#include <vector>
// Supply the inline lifecycle omitted by the recovered template header.
#include "Gff4/Template.h"
// The rooted-file header has an independent legacy vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector


__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

namespace Gff4 {
unsigned int __cdecl DefineMapTravelPointStruct(void* builder);
}

// FUNCTION: 0x007C7420
unsigned int __cdecl Gff4::DefineMapTravelPointStruct(void* builder)
{
    Gff4::Template local(0x5250414d);
    AddFieldInline(local, 0x419a, 8);
    AddFieldInline(local, 0x419b, 8);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&local);
}
