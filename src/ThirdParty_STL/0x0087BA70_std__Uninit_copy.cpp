#include <memory>
#include <StdWString.h>
namespace InputMapper { struct Entry { unsigned int word; unsigned int state; std::wstring text; bool ignoreModifiers; }; }
// FUNCTION: 0x0087BA70 std::_Uninit_copy<InputMapper::Entry*,InputMapper::Entry*,std::allocator<InputMapper::Entry>>
template InputMapper::Entry* std::_Uninit_copy(InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*, std::allocator<InputMapper::Entry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
