#include <vector>
class Resources { public: int unk0; void Release(); };
class TlkFile {};
class CTlkTable { public: struct TlkEntry { TlkFile* file; Resources resource; int unk8; ~TlkEntry() { resource.Release(); } }; };
namespace std { template<> CTlkTable::TlkEntry* _Copy_opt<CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag>(CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x004E5400 std::vector<CTlkTable::TlkEntry>::operator=
template class std::vector<CTlkTable::TlkEntry>;

