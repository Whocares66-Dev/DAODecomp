#include <vector>
#include <string>
#include <memory>
// FUNCTION: 0x0050DC10 std::_Uninit_move
void* force_it = (void*)(std::wstring*(*)(std::wstring*, std::wstring*, std::wstring*, std::allocator<std::wstring>&, std::_Swap_move_tag, std::_Range_checked_iterator_tag))&std::_Uninit_move<std::wstring*, std::wstring*, std::allocator<std::wstring> >;
