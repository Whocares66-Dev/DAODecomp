#include <string>
#include <utility>
#include <new>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
class InputModeGroup {
public:
    InputModeGroup(const InputModeGroup&);
    ~InputModeGroup();
};
typedef std::pair<const std::wstring, InputModeGroup> InputPair;
// FUNCTION: 0x0088FE30 std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,InputModeGroup>::pair
void make_pair_copy(void* p, const InputPair& source) { new (p) InputPair(source); }

