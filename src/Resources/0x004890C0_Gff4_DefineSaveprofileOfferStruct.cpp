#include <string.h>
// Isolate the rooted-file header's legacy vector from the STL specialization.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Complete the inline lifetime operations without changing either class layout.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

class OnlineFeatures;
namespace Gff4 {
struct FileArgument { RootedFile* file; };
struct TemplateArgument { Template* builder; };
void __fastcall DefineSaveprofileOfferStructFields(OnlineFeatures* context, TemplateArgument builder, FileArgument file);
int __fastcall DefineSaveprofileOfferStruct(OnlineFeatures* context, FileArgument file);
}

// FUNCTION: 0x004890C0
int __fastcall Gff4::DefineSaveprofileOfferStruct(OnlineFeatures* context, FileArgument file)
{
    Template t(0x5246464f);
    TemplateArgument builder = { &t };
    DefineSaveprofileOfferStructFields(context, builder, file);
    int r = file.file->AddTemplate(&t);
    return r;
}

