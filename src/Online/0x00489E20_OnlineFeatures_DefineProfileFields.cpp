// RootedFile's private vector declaration predates the standard vector header.
#define std RootedFileStd
#include "Gff4/RootedFile.h"
#undef std
#include "Gff4/Template.h"

class OnlineFeatures;

namespace Gff4 {
__forceinline Template::Template(unsigned int id)
    : templateId(0), fieldCount(0), unk8(0), fields(0) {
    templateId = id;
}

struct FileArgument { Gff4::RootedFile* file; };
int __fastcall DefineSaveprofileProfileStruct(OnlineFeatures* context, FileArgument file);
int __fastcall DefineSaveprofileAddinStruct(OnlineFeatures* context, FileArgument file);
int __fastcall DefineSaveprofileOfferStruct(OnlineFeatures* context, FileArgument file);
class LocalTemplate : public Template {
public:
    LocalTemplate(unsigned int id) : Template(id) {}
    ~LocalTemplate() {
        reinterpret_cast<RootedFileStd::vector<void*>*>(&fields)->_Tidy();
    }
};

static __forceinline void Add(Template& t, unsigned int id, unsigned int type) {
    typedef void (Template::*DeclaredMethod)(unsigned int, FieldType);
    typedef void (Template::*TypeWordMethod)(unsigned int, TypeWord);
    DeclaredMethod method = &Template::AddField;
    (t.*reinterpret_cast<TypeWordMethod>(method))(id, TypeWord(type));
}

}


class OnlineFeatures {
public:
    bool DefineProfileFields(void* file);
private:
    char pad0[0x74];
};

// FUNCTION: 0x00489E20
bool OnlineFeatures::DefineProfileFields(void* file)
{
    Gff4::FileArgument argument = { static_cast<Gff4::RootedFile*>(file) };
    unsigned int profile = (unsigned int)Gff4::DefineSaveprofileProfileStruct(this, argument);
    unsigned int addin = (unsigned int)Gff4::DefineSaveprofileAddinStruct(this, argument);
    unsigned int offer = (unsigned int)Gff4::DefineSaveprofileOfferStruct(this, argument);
    Gff4::LocalTemplate t(0);
    Gff4::Add(t, 0x6592, 0xe);
    Gff4::Add(t, 0x6590, 5);
    Gff4::Add(t, 0x6591, 5);
    Gff4::Add(t, 0x6593, profile | 0xc0000000);
    Gff4::Add(t, 0x65f4, addin | 0xc0000000);
    Gff4::Add(t, 0x65f5, offer | 0xc0000000);
    Gff4::RootedFile* rf = (Gff4::RootedFile*)file;
    rf->DefineRootTemplate(&t);
    return rf->CommitRootBlock();
}
