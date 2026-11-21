// Candidate for 0x00648460 SaveGame::BuildStorySoFarTemplate.

#include <string.h>

namespace std {
template <class T>
class vector {
public:
    vector();
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* first;
    void* last;
    void* end;
    void* pad;
};
}

namespace Gff4 {
union FieldType {
    unsigned int word;
    FieldType(unsigned int w) : word(w) {}
    FieldType(const FieldType& o) : word(o.word) {}
};
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
class Template {
public:
    Template(unsigned int i) : fields(0) { h.id = i; }
    Hdr h;
    std::vector<void*> fields;
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddTypedField(unsigned int id, unsigned int w) { AddField(id, FieldType(w)); }
};
class RootedFile {
public:
    unsigned int AddTemplate(Template* templateByValue);
};
}

class SaveGame {
public:
    unsigned int BuildStorySoFarTemplate(Gff4::RootedFile* file);
    unsigned int BuildStoryEventTemplate(void* file);
    unsigned int BuildStoryLevelUpTemplate(void* file);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
};

// FUNCTION: 0x00648460
unsigned int SaveGame::BuildStorySoFarTemplate(Gff4::RootedFile* file)
{
    unsigned int uVar1 = BuildStoryEventTemplate(file);
    unsigned int uVar2 = BuildStoryLevelUpTemplate(file);
    Gff4::Template tmpl(0x31465353);
    tmpl.AddTypedField(0x424a, uVar1 | 0xc0000000);
    tmpl.AddTypedField(0x424f, uVar2 | 0xc0000000);
    return file->AddTemplate(&tmpl);
}
