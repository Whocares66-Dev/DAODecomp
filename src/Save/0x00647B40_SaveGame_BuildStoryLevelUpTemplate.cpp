#include <string.h>
#include "Gff4/TypeWord.h"
namespace std { template<class T> struct vector { int pad[4]; vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); } }; }
namespace Gff4 {
struct Hdr { unsigned int id; int a,b,c; Hdr() { memset(this,0,16); } };
class Template { public: Hdr h; std::vector<void*> fields; Template(unsigned int i) : fields(0) { h.id=i; } void AddField(unsigned int, TypeWord); void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); } };
class RootedFile { public: int AddTemplate(void*); };
}
class SaveGame { public: static unsigned int __stdcall BuildStoryLevelUpTemplate(Gff4::RootedFile*); };
// FUNCTION: 0x00647B40
unsigned int __stdcall SaveGame::BuildStoryLevelUpTemplate(Gff4::RootedFile* file)
{
    Gff4::Template root(0x4c465353);
    root.AddField(0x424b, 4);
    root.AddField(0x424c, 4);
    root.AddField(0x424d, 6);
    root.AddField(0x4250, 0xe);
    root.AddField(0x4251, 5);
    root.AddField(0x4252, 5);
    root.AddField(0x4253, 5);
    root.AddField(0x4254, 5);
    root.AddField(0x4255, 5);
    root.AddField(0x4256, 5);
    root.AddField(0x4257, 5);
    root.AddField(0x4258, 0x80000004);
    root.AddField(0x4259, 0x80000004);
    root.AddField(0x425a, 0x80000004);

    Gff4::Template a(0x41465353);
    a.AddField(0x425c, 5);
    a.AddField(0x425d, 5);
    root.AddField(0x425b, file->AddTemplate(&a) | 0xc0000000);

    Gff4::Template b(0x50514553);
    b.AddField(0x425f, 4);
    b.AddField(0x4260, 0xe);
    b.AddField(0x4261, 5);

    Gff4::Template c(0x49465353);
    c.AddField(0x4262, 4);
    c.AddField(0x4263, 4);
    b.AddField(0x4264, file->AddTemplate(&c) | 0xc0000000);
    root.AddField(0x425e, file->AddTemplate(&b) | 0xc0000000);
    return file->AddTemplate(&root);
}
