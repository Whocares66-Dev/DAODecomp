#include <vector>
class Resources { public: void Release(); ~Resources() { Release(); } int unk0; int unk4; };
class CTlkTable { public: struct TlkEntry { int unk0; Resources resource; }; };
namespace std {
template<> CTlkTable::TlkEntry* _Copy_opt<CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag>(CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x004E4AA0 std::vector<CTlkTable::TlkEntry>::erase
template class std::vector<CTlkTable::TlkEntry>;

