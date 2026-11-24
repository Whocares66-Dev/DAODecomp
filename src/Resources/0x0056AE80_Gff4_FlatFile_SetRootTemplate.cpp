#include "Gff4/Template.h"
namespace Gff4 {
class File { public: Template MakeAlignedStruct(Template args); int Reset(const Template& aligned); };
class FlatFile { public: unsigned int SetRootTemplate(void* tmpl); };
}
// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void* tmpl) {
    // the aligned copy is the call's temporary, destroyed after Reset
    return ((Gff4::File*)this)->Reset(((Gff4::File*)this)->MakeAlignedStruct(*(Gff4::Template*)tmpl));
}
