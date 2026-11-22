#include "Gff4/Template.h"

// The layout specialization in Template.h does not declare the STL cleanup
// member. Bind its existing x86 entry point (this in ECX, no stack args).
extern "C" void __fastcall TidyTemplateFields(std::vector<void*>&);
#pragma comment(linker, "/alternatename:@TidyTemplateFields@4=?_Tidy@?$vector@PAXV?$allocator@PAX@std@@@std@@IAEXXZ")
namespace std {
template<> inline void allocator<Gff4::Template>::destroy(Gff4::Template* p) {
    TidyTemplateFields(p->fields);
}
}
namespace stdext {
template<> Gff4::Template* unchecked_copy(Gff4::Template*, Gff4::Template*, Gff4::Template*);
}
// FUNCTION: 0x004DD990 std::vector<Gff4::Template>::erase
template std::vector<Gff4::Template>::iterator std::vector<Gff4::Template>::erase(iterator, iterator);
