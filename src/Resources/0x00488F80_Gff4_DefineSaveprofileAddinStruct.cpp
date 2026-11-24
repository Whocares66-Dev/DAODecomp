#include <string.h>
// Isolate the rooted-file header's minimal vector from the STL declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the recovered specialization's inline cleanup.
#include "Gff4/Template.h"


class OnlineFeatures;
namespace Gff4 {
struct FileArgument { RootedFile* file; };
struct TemplateArgument { Template* builder; };
void __fastcall DefineSaveprofileAddinStructFields(OnlineFeatures* context, TemplateArgument builder, FileArgument file);
int __fastcall DefineSaveprofileAddinStruct(OnlineFeatures* context, FileArgument file);
}

// FUNCTION: 0x00488F80
int __fastcall Gff4::DefineSaveprofileAddinStruct(OnlineFeatures* context, FileArgument file)
{
    Template t(0x4e494441);
    TemplateArgument builder = { &t };
    DefineSaveprofileAddinStructFields(context, builder, file);
    int r = file.file->AddTemplate(&t);
    return r;
}

