#include <memory>
namespace Gff4 { struct Part { ~Part(); }; struct Template { int a[1]; Part p; int b[6]; Template(const Template&); }; }
namespace std { template<> void _Construct<Gff4::Template, Gff4::Template>(Gff4::Template*, const Gff4::Template&); }
// FUNCTION: 0x004DDB90 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(Gff4::Template*, unsigned int, const Gff4::Template&, std::allocator<Gff4::Template>&);
