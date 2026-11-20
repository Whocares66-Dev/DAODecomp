// Candidate for 0x0050DA20 std::_Destroy_range<std::wstring>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <string>
#include <memory>

// FUNCTION: 0x0050DA20 std::_Destroy_range
void std_Destroy_range_wstring(std::wstring* first, std::wstring* last, std::allocator<std::wstring>& al)
{
    std::_Destroy_range(first, last, al);
}
