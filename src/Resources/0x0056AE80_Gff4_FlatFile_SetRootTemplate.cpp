#include <vector>
// Restore the recovered specialization's copy and cleanup operations.
#define end end; vector() {} vector(const vector&); void _Tidy() throw(); ~vector() { _Tidy(); }
#include "Gff4/Template.h"
#undef end
namespace Gff4 {
class File { public: void* MakeAlignedStruct(void* out, Template args); int Reset(void* view); };
class FlatFile { public: unsigned int SetRootTemplate(void* tmpl); };
}
// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void* tmpl) {
    int out[4];
    void* view = ((Gff4::File*)this)->MakeAlignedStruct(out, *(Gff4::Template*)tmpl);
    std::vector<void*> local;
    return ((Gff4::File*)this)->Reset(view);
}
