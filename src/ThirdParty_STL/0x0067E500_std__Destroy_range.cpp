#include <memory>
#include <memory>

namespace std {
class wstring { public: int pad[7]; ~wstring(); };
}

namespace CCArea {
struct StageEntry {
    int pad0[6];
    std::wstring first;
    std::wstring second;
};
}

// FUNCTION: 0x0067E500 std::_Destroy_range<CCArea::StageEntry,std::allocator<CCArea::StageEntry>>
template void std::_Destroy_range(CCArea::StageEntry*, CCArea::StageEntry*, std::allocator<CCArea::StageEntry>&, std::_Nonscalar_ptr_iterator_tag);
