#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int d[6]; }; } } } }
typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue ParameterValue;
// FUNCTION: 0x007D3730 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,ParameterValue>>::_Lbound
template class std::map<std::wstring,ParameterValue>; template class std::_Tree<std::_Tmap_traits<std::wstring,ParameterValue,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,ParameterValue> >,false> >;
