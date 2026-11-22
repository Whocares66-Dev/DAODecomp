#include <string.h>
#define private public
#define protected public
#include "Gff4/Template.h"
#undef protected
#undef private
#define vector rooted_vector
#include "Gff4/RootedFile.h"
#undef vector
namespace std { template<> void vector<int*>::_Tidy() throw(); }

inline Gff4::Template::Template(unsigned int id)
    : unkC(unkC), fields((memset(this, 0, 16), 0)) {
    templateId = id;
}

struct ScopedTemplate : Gff4::Template {
    ScopedTemplate(unsigned int id) : Gff4::Template(id) {}
    ~ScopedTemplate() { ((std::vector<int*>*)&fields)->_Tidy(); }
};

// The binary constructs each four-byte type word directly in the argument slot.
inline void AddStoryField(Gff4::Template& tmpl, unsigned int id, unsigned int value)
{
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*WordMethod)(unsigned int, Gff4::TypeWord);
    FieldMethod addField = &Gff4::Template::AddField;
    (tmpl.*reinterpret_cast<WordMethod>(addField))(id, Gff4::TypeWord(value));
}
class SaveGame {
public:
    static unsigned int __stdcall BuildStoryEventTemplate(void* file);
};

// FUNCTION: 0x00647A60
unsigned int __stdcall SaveGame::BuildStoryEventTemplate(void* file)
{
    ScopedTemplate tmpl(0x45465353);
    AddStoryField(tmpl, 0x424b, 4);
    AddStoryField(tmpl, 0x424c, 4);
    AddStoryField(tmpl, 0x424d, 6);
    AddStoryField(tmpl, 0x424e, 0xe);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}






