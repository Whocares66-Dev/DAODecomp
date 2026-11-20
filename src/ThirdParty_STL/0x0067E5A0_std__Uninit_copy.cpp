#include <vector>
#include <string>
#include <algorithm>
#include <memory>
namespace CCArea { struct StageEntry { int floats[6]; std::wstring a; std::wstring b; StageEntry(const StageEntry&); ~StageEntry(); }; }
// FUNCTION: 0x0067E5A0 std::_Uninit_copy<CCArea::StageEntry*,CCArea::StageEntry*,std::allocator<CCArea::StageEntry>>
template CCArea::StageEntry* std::_Uninit_copy(CCArea::StageEntry*, CCArea::StageEntry*, CCArea::StageEntry*, std::allocator<CCArea::StageEntry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

