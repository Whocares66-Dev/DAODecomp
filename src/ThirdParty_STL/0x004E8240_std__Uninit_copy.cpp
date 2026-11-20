#include <vector>
struct unk_8byte { int a, b; };
namespace std { template<> vector<unk_8byte>::~vector(); }
struct Elem14 { short value; std::vector<unk_8byte> items; };
namespace std { template<> __forceinline void _Destroy(Elem14* p) { p->~Elem14(); } }
// FUNCTION: 0x004E8240 std::_Uninit_copy<Elem14*>
template Elem14* std::_Uninit_copy(Elem14*, Elem14*, Elem14*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
