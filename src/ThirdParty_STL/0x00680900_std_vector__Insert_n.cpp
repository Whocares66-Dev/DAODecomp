#include <vector>
#include <string>
class AreaEntry {
public:
    float data[6];
    std::wstring name; std::wstring path;
    AreaEntry();
    AreaEntry(const AreaEntry&);
    ~AreaEntry();
};
template __declspec(noinline) void std::_Destroy_range(AreaEntry*, AreaEntry*, std::allocator<AreaEntry>&, std::_Nonscalar_ptr_iterator_tag);
// FUNCTION: 0x00680900 std::vector<AreaEntry>::_Insert_n
template class std::vector<AreaEntry>;

