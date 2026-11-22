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
int __fastcall DefineSaveprofileAddinTokenStruct(OnlineFeatures* context, FileArgument file);
int __fastcall DefineSaveprofileAchievementStruct(OnlineFeatures* context, FileArgument file);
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


namespace Gff4 {
struct BuilderArgument { Template* builder; };
int __fastcall DefineSaveprofileProfileStructFields(OnlineFeatures* context, BuilderArgument builder, FileArgument file);
}

// FUNCTION: 0x00489AE0
int __fastcall Gff4::DefineSaveprofileProfileStruct(OnlineFeatures* context, FileArgument argument)
{
    unsigned int tok = DefineSaveprofileAddinTokenStruct(context, argument);
    unsigned int ach = DefineSaveprofileAchievementStruct(context, argument);
    LocalTemplate t(0x464f5250);
    BuilderArgument builder = { &t };
    DefineSaveprofileProfileStructFields(context, builder, argument);
    Add(t, 0x6596, ach | 0xc0000000);
    Add(t, 0x65ff, tok | 0xc0000000);
    return argument.file->AddTemplate(&t);
}