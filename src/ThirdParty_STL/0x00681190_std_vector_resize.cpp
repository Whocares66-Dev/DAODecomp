#include <vector>
#include <string>
class AreaEntry {
public:
    char pad0[0x18];
    std::wstring name;
    std::wstring path;
    AreaEntry();
    ~AreaEntry();
};
// FUNCTION: 0x00681190 std::vector<AreaEntry>::resize
template void std::vector<AreaEntry>::resize(unsigned int, AreaEntry);
