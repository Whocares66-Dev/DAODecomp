// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 97 bytes identical, only constructor name reference at +0x4c rejected. Explicit __forceinline instantiation of std::pair copy ctor expands key and six floats; explicit __declspec(noinline) instantiation of real VC8 std::basic_string wchar_t copy ctor preserves original call. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right because wstring is the real VC8 typedef of basic_string<wchar_t>; compiler emits basic_string::basic_string and tools/daodb.py normalizes the class typedef but not its constructor member name. No truthful source rename is possible with required real STL headers; stopped under AGENTS.md NAME rule.
#include <map>
#include <string>

namespace EC {
struct RoomBounds {
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
    std::wstring name;
};
}

template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template __forceinline std::pair<const int, EC::RoomBounds>::pair(const std::pair<const int, EC::RoomBounds>&);
// FUNCTION: 0x005CFE60 std::_Tree_nod<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<int const,EC::RoomBounds> >,0> >::_Node::_Node
template class std::map<int, EC::RoomBounds>;
template class std::_Tree<std::_Tmap_traits<int, EC::RoomBounds, std::less<int>, std::allocator<std::pair<const int, EC::RoomBounds> >, false> >;


