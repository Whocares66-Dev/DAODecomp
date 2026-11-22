#include <new>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> struct vector<T, allocator<T> > {
    void* proxy; Gff4::Field* first; Gff4::Field* last; void* end;
    vector(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<class T, class D, class P> void _Sort(T, T, D, P);
}
void __cdecl _invalid_parameter_noinfo();
namespace Gff4 {
struct AlignedDef { struct {unsigned a,b,c,count;} header; std::vector<Template> fields; };
class File { public: AlignedDef MakeSortedStruct(AlignedDef); };
}
namespace Gff4 {
 __forceinline Field* CheckedEnd(std::vector<Template>& v) { Field* last=v.last; Field* first=v.first; if(first>last) _invalid_parameter_noinfo(); return last; }
 __forceinline Field* CheckedBegin(std::vector<Template>& v) { Field* last=v.last; Field* first=v.first; if(first>last) _invalid_parameter_noinfo(); return first; }
}
// FUNCTION: 0x00A2B720
Gff4::AlignedDef Gff4::File::MakeSortedStruct(AlignedDef def) {

    Field* last = CheckedEnd(def.fields);
    Field* first = CheckedBegin(def.fields);
    std::_Sort(first, last, last - first, Field::LabelLess);
    if (!def.header.count) def.header.count = 1;
    return def;
}


