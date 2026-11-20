#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue { int data[6]; ParameterValue(const ParameterValue&); ParameterValue(); ~ParameterValue(); bool operator==(const ParameterValue&) const; bool operator<(const ParameterValue&) const; };
}}}}
typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue ParameterValue;
typedef std::_Tmap_traits<std::wstring,ParameterValue,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,ParameterValue> >,false> Traits;
template<> std::_Tree_nod<Traits>::_Node::_Node(_Node*, _Node*, _Node*, const Traits::value_type&, char);
// FUNCTION: 0x007CFF50 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::_Buynode
template class std::map<std::wstring, ParameterValue>;
template class std::_Tree<std::_Tmap_traits<std::wstring,ParameterValue,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,ParameterValue> >,false> >;

