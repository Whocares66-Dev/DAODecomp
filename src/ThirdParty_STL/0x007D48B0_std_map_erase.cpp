#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int data[6]; }; } } } }
typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue Value;
// FUNCTION: 0x007D48B0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;

