#include <memory>
#include "Gff4/Template.h"

namespace {
void __fastcall releaseFields(std::vector<void*>& fields)
{
    if (fields.first)
        std::allocator<void*>().deallocate(fields.first, fields.end - fields.first);
    fields.first = fields.last = fields.end = 0;
}
}

namespace std {
template<> void _Construct<Gff4::Template, Gff4::Template>(Gff4::Template*, const Gff4::Template&);

template<> inline void allocator<Gff4::Template>::destroy(Gff4::Template* value)
{
    releaseFields(value->fields);
    value->~Template();
}
}

// FUNCTION: 0x004DDB90 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(Gff4::Template*, unsigned int, const Gff4::Template&, std::allocator<Gff4::Template>&);
