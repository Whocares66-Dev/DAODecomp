#include <string.h>
// Keep RootedFile's legacy vector separate from the VC8 vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply cleanup and value construction omitted by the verified declarations.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end
inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value) {
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}
class SaveGame { public: static unsigned int __stdcall BuildStoryLevelUpTemplate(Gff4::RootedFile*); };
// FUNCTION: 0x00647B40
unsigned int __stdcall SaveGame::BuildStoryLevelUpTemplate(Gff4::RootedFile* file)
{
    Gff4::Template root(0x4c465353);
    AddFieldInline(root, 0x424b, 4);
    AddFieldInline(root, 0x424c, 4);
    AddFieldInline(root, 0x424d, 6);
    AddFieldInline(root, 0x4250, 0xe);
    AddFieldInline(root, 0x4251, 5);
    AddFieldInline(root, 0x4252, 5);
    AddFieldInline(root, 0x4253, 5);
    AddFieldInline(root, 0x4254, 5);
    AddFieldInline(root, 0x4255, 5);
    AddFieldInline(root, 0x4256, 5);
    AddFieldInline(root, 0x4257, 5);
    AddFieldInline(root, 0x4258, 0x80000004);
    AddFieldInline(root, 0x4259, 0x80000004);
    AddFieldInline(root, 0x425a, 0x80000004);

    Gff4::Template a(0x41465353);
    AddFieldInline(a, 0x425c, 5);
    AddFieldInline(a, 0x425d, 5);
    AddFieldInline(root, 0x425b, file->AddTemplate(&a) | 0xc0000000);

    Gff4::Template b(0x50514553);
    AddFieldInline(b, 0x425f, 4);
    AddFieldInline(b, 0x4260, 0xe);
    AddFieldInline(b, 0x4261, 5);

    Gff4::Template c(0x49465353);
    AddFieldInline(c, 0x4262, 4);
    AddFieldInline(c, 0x4263, 4);
    AddFieldInline(b, 0x4264, file->AddTemplate(&c) | 0xc0000000);
    AddFieldInline(root, 0x425e, file->AddTemplate(&b) | 0xc0000000);
    return file->AddTemplate(&root);
}
