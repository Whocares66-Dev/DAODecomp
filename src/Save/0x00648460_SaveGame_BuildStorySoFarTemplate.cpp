// Candidate for 0x00648460 SaveGame::BuildStorySoFarTemplate.

#include <string.h>
// Isolate the rooted-file header's legacy one-parameter vector.
#define std RootedFileStd
#include "Gff4/RootedFile.h"
#undef std
#include "Gff4/Template.h"

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(this, 0, 16), unkC)), fields(0)
{
    templateId = id;
}

namespace {
struct FieldWord : Gff4::FieldType {
    FieldWord(unsigned int word) { value = word; }
    FieldWord(const FieldWord& other) { value = other.value; }
};
struct SaveTemplate : Gff4::Template {
    SaveTemplate(unsigned int id) : Gff4::Template(id) {}
    ~SaveTemplate() { reinterpret_cast<RootedFileStd::vector<void*>*>(&fields)->_Tidy(); }
    __forceinline void AddTypedField(unsigned int id, unsigned int word) {
        typedef void (Gff4::Template::*HeaderMethod)(unsigned int, Gff4::FieldType);
        typedef void (Gff4::Template::*WordMethod)(unsigned int, FieldWord);
        (this->*reinterpret_cast<WordMethod>(static_cast<HeaderMethod>(&Gff4::Template::AddField)))(id, FieldWord(word));
    }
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
    SaveTemplate tmpl(0x31465353);
    tmpl.AddTypedField(0x424a, uVar1 | 0xc0000000);
    tmpl.AddTypedField(0x424f, uVar2 | 0xc0000000);
    return file->AddTemplate(&tmpl);
}
