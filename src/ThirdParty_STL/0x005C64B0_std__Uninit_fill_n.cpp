#include <memory>
namespace SmartData { struct TokenPath { int data[35]; TokenPath(const TokenPath&); ~TokenPath(); }; }
namespace std { template<> void _Construct<SmartData::TokenPath, SmartData::TokenPath>(SmartData::TokenPath*, const SmartData::TokenPath&);  }
// Copies TokenPath into successive uninitialized elements.
// FUNCTION: 0x005C64B0 std::_Uninit_fill_n
 template void stdext::unchecked_uninitialized_fill_n(SmartData::TokenPath*, unsigned int, const SmartData::TokenPath&, std::allocator<SmartData::TokenPath>&);
