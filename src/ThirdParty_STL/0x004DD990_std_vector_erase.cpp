#include <vector>
namespace std { template<> void vector<void*>::_Tidy(); }
namespace Gff4 { struct Template { int unk0[4]; std::vector<void*> fields; }; }
// FUNCTION: 0x004DD990 std::vector<Gff4::Template>::erase
template class std::vector<Gff4::Template>;
