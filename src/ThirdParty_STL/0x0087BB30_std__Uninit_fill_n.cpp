#include <memory>
#include <StdWString.h>
namespace InputMapper {
struct Entry {
    unsigned int word;
    unsigned int state;
    std::wstring text;
    bool ignoreModifiers;
};
}
namespace std {
template<> void _Construct<InputMapper::Entry, InputMapper::Entry>(InputMapper::Entry*, const InputMapper::Entry&);
}
// FUNCTION: 0x0087BB30 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(InputMapper::Entry*, unsigned int, const InputMapper::Entry&, std::allocator<InputMapper::Entry>&);
