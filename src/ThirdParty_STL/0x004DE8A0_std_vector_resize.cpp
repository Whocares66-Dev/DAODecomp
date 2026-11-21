#include <vector>
template<> void std::vector<void*>::_Tidy() throw();
namespace Gff4 { struct Template { int unk0[4]; std::vector<void*> unk10; }; }
// FUNCTION: 0x004DE8A0 std::vector<Gff4::Template>::resize
template class std::vector<Gff4::Template>;
