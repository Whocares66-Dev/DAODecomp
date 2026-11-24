#include <string.h>
// Isolate RootedFile's minimal vector from the STL declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline cleanup omitted from the verified specialization.
#include "Gff4/Template.h"


// Keep the implicit FieldType conversion inside an inline forwarding helper.
__forceinline void AddMetaField(Gff4::Template& t, unsigned id, unsigned k) { t.AddField(id, k); }
struct SaveGame {
    static unsigned char __stdcall BuildMetaTemplate(Gff4::RootedFile* file);
};


// FUNCTION: 0x00647710
unsigned char __stdcall SaveGame::BuildMetaTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t(0);
    AddMetaField(t, 0x41a7, 0xe);
    AddMetaField(t, 0x41a0, 0xe);
    AddMetaField(t, 0x407f, 0xe);
    AddMetaField(t, 0x41a1, 5);
    AddMetaField(t, 0x41a2, 5);
    AddMetaField(t, 0x41a3, 5);
    AddMetaField(t, 0x41a4, 5);
    AddMetaField(t, 0x41a5, 5);
    AddMetaField(t, 0x41a6, 5);
    AddMetaField(t, 0x41a8, 0xe);
    AddMetaField(t, 0x41a9, 0xe);
    AddMetaField(t, 0x41aa, 0xe);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}


